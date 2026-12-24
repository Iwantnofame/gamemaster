/**
 * @file audio_filter.h
 * @brief Cycle-accurate 1-bit speaker audio synthesizer and low-pass filter.
 *
 * Converts high-frequency 1-bit Port C toggles into clean 48kHz 16-bit PCM audio.
 */

#ifndef AUDIO_FILTER_H
#define AUDIO_FILTER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AUDIO_BUFFER_SAMPLES 2048

typedef struct {
    uint32_t sample_rate;     /* e.g. 48000 Hz */
    uint32_t cpu_clock;       /* 12,000,000 Hz */
    uint32_t cycles_per_sample; /* cpu_clock / sample_rate (e.g. 250) */

    uint32_t sample_cycle_accum;
    uint32_t high_cycle_accum;
    uint32_t last_toggle_cycle;
    uint8_t  current_level;

    /* Single-pole IIR low-pass filter state */
    int32_t  filter_prev_out;
    int32_t  filter_alpha;    /* Fixed-point 16.16 filter coefficient */
    int32_t  dc_prev_input;
    int32_t  dc_prev_output;
    int32_t  dc_block_coeff;

    /* Ring buffer for outgoing PCM audio (16-bit signed mono) */
    int16_t  ring_buffer[AUDIO_BUFFER_SAMPLES];
    uint32_t rb_read_pos;
    uint32_t rb_write_pos;
} audio_synth_t;

void audio_synth_init(audio_synth_t *synth, uint32_t sample_rate, uint32_t cpu_clock);
void audio_synth_reset(audio_synth_t *synth);

/* Called whenever Port C bit 4 changes state or at end of execution slice */
void audio_synth_set_level(audio_synth_t *synth, uint8_t level, uint32_t current_cpu_cycle);

/* Advance audio synthesizer to current CPU cycle, generating PCM samples */
void audio_synth_advance(audio_synth_t *synth, uint32_t current_cpu_cycle);

/* Read generated 16-bit PCM samples from ring buffer */
uint32_t audio_synth_read_samples(audio_synth_t *synth, int16_t *dest, uint32_t max_samples);

#ifdef __cplusplus
}
#endif

#endif /* AUDIO_FILTER_H */
