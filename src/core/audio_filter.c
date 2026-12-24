/**
 * @file audio_filter.c
 * @brief Cycle-accurate 1-bit audio downsampler and low-pass filter.
 */

#include "audio_filter.h"
#include <string.h>

void audio_synth_init(
    audio_synth_t *synth,
    uint32_t sample_rate,
    uint32_t cpu_clock
)
{
    synth->sample_rate =
        (sample_rate > 0)
            ? sample_rate
            : 48000;

    synth->cpu_clock =
        (cpu_clock > 0)
            ? cpu_clock
            : 6000000;

    synth->cycles_per_sample =
        synth->cpu_clock /
        synth->sample_rate;

    if (synth->cycles_per_sample == 0) {
        synth->cycles_per_sample = 250;
    }

    /*
     * Previous filter was quite aggressive and tended to smear the
     * 1-bit waveform into hiss/static.
     *
     * Use a much lighter smoothing factor so the square-wave character
     * of the original hardware survives.
     *
     * ~0.12 in 16.16 fixed point.
     */
    synth->filter_alpha = 7864;

    synth->filter_prev_out = 0;
    synth->dc_block_coeff = 65208;
    synth->dc_prev_input = 0;
    synth->dc_prev_output = 0;

    audio_synth_reset(synth);
}

void audio_synth_reset(audio_synth_t *synth)
{
    synth->sample_cycle_accum = 0;
    synth->high_cycle_accum   = 0;
    synth->last_toggle_cycle  = 0;

    synth->current_level =
        0;

    synth->filter_prev_out =
        0;
    synth->dc_prev_input = 0;
    synth->dc_prev_output = 0;

    synth->rb_read_pos  = 0;
    synth->rb_write_pos = 0;

    memset(
        synth->ring_buffer,
        0,
        sizeof(synth->ring_buffer)
    );
}

static void produce_sample(
    audio_synth_t *synth
)
{
    uint32_t high;
    uint32_t total;

    int32_t raw_sample;
    int32_t filtered;
    int32_t diff;
    int32_t dc_blocked;

    uint32_t next_write;

    high =
        synth->high_cycle_accum;

    total =
        synth->cycles_per_sample;

    if (high > total) {
        high = total;
    }

    /*
     * Convert pulse width to signal amplitude.
     *
     * 0% duty   -> -28000
     * 50% duty  ->     0
     * 100% duty -> +28000
     *
     * This gives the mixer much more usable dynamic range than the
     * previous ±12000 scaling.
     */
    raw_sample =
        ((int32_t)high * 56000 /
         (int32_t)total) - 28000;

    /*
     * Light single-pole smoothing.
     */
    diff =
        raw_sample -
        synth->filter_prev_out;

    filtered =
        synth->filter_prev_out +
        ((diff * synth->filter_alpha) >> 16);

    synth->filter_prev_out = filtered;

    dc_blocked = filtered - synth->dc_prev_input +
        (int32_t)(((int64_t)synth->dc_block_coeff *
                   (int64_t)synth->dc_prev_output) >> 16);
    synth->dc_prev_input = filtered;
    synth->dc_prev_output = dc_blocked;

    if (dc_blocked > 32767) dc_blocked = 32767;
    if (dc_blocked < -32768) dc_blocked = -32768;

    next_write =
        (synth->rb_write_pos + 1) %
        AUDIO_BUFFER_SAMPLES;

    if (next_write != synth->rb_read_pos) {
        synth->ring_buffer[
            synth->rb_write_pos
        ] = (int16_t)dc_blocked;

        synth->rb_write_pos =
            next_write;
    }

    synth->high_cycle_accum =
        0;
}

void audio_synth_advance(
    audio_synth_t *synth,
    uint32_t current_cpu_cycle
)
{
    uint32_t elapsed;

    if (current_cpu_cycle <
        synth->last_toggle_cycle) {
        synth->last_toggle_cycle =
            current_cpu_cycle;

        return;
    }

    elapsed =
        current_cpu_cycle -
        synth->last_toggle_cycle;

    synth->last_toggle_cycle =
        current_cpu_cycle;

    while (elapsed > 0) {
        uint32_t needed;

        needed =
            synth->cycles_per_sample -
            synth->sample_cycle_accum;

        if (elapsed >= needed) {
            if (synth->current_level) {
                synth->high_cycle_accum +=
                    needed;
            }

            synth->sample_cycle_accum =
                0;

            produce_sample(synth);

            elapsed -= needed;
        } else {
            if (synth->current_level) {
                synth->high_cycle_accum +=
                    elapsed;
            }

            synth->sample_cycle_accum +=
                elapsed;

            elapsed = 0;
        }
    }
}

void audio_synth_set_level(
    audio_synth_t *synth,
    uint8_t level,
    uint32_t current_cpu_cycle
)
{
    level = level ? 1 : 0;

    if (level ==
        synth->current_level) {
        return;
    }

    /*
     * Advance the synthesizer up to the exact cycle where the level
     * changes before updating the state.
     */
    audio_synth_advance(
        synth,
        current_cpu_cycle
    );

    synth->current_level =
        level;
}

uint32_t audio_synth_read_samples(
    audio_synth_t *synth,
    int16_t *dest,
    uint32_t max_samples
)
{
    uint32_t count = 0;

    while (count < max_samples &&
           synth->rb_read_pos !=
           synth->rb_write_pos) {
        dest[count++] =
            synth->ring_buffer[
                synth->rb_read_pos
            ];

        synth->rb_read_pos =
            (synth->rb_read_pos + 1) %
            AUDIO_BUFFER_SAMPLES;
    }

    return count;
}