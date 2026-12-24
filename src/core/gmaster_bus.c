/**
 * @file gmaster_bus.c
 * @brief Hartung Game Master memory architecture, I/O ports, and system bus.
 */

#include "gmaster.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------------------------------------------------------------------------
 * CRC32
 * ------------------------------------------------------------------------- */

static uint32_t calc_crc32(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    size_t i;
    int bit;

    if (!data) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        crc ^= data[i];

        for (bit = 0; bit < 8; bit++) {
            crc =
                (crc >> 1) ^
                (0xEDB88320u &
                 (uint32_t)(-(int32_t)(crc & 1u)));
        }
    }

    return ~crc;
}

/* -------------------------------------------------------------------------
 * Palette definitions
 * ------------------------------------------------------------------------- */

static const uint32_t s_palettes[
    GMASTER_PALETTE_COUNT
][2] = {
    [GMASTER_PALETTE_ORIGINAL] = {
        0xFF8A9A5B,
        0xFF2B3D26
    },

    [GMASTER_PALETTE_BW] = {
        0xFFE0E0D8,
        0xFF101410
    },

    [GMASTER_PALETTE_AMBER] = {
        0xFF2A1C00,
        0xFFFFB000
    },

    [GMASTER_PALETTE_CYAN] = {
        0xFF0D2530,
        0xFF70E0D0
    }
};

/* -------------------------------------------------------------------------
 * Diagnostic tracing
 * ------------------------------------------------------------------------- */

static void gmaster_trace_speaker(
    const gmaster_t *sys,
    uint64_t audio_read_number
)
{
    (void)sys;
    (void)audio_read_number;
}

/* -------------------------------------------------------------------------
 * Audio timing
 * ------------------------------------------------------------------------- */

static uint32_t gmaster_audio_timestamp(
    const gmaster_t *sys
)
{
    if (!sys) {
        return 0;
    }

    return (uint32_t)sys->cpu.total_cycles;
}

static void gmaster_rebase_audio_timestamp(
    gmaster_t *sys
)
{
    if (!sys) {
        return;
    }

    sys->audio.last_toggle_cycle =
        gmaster_audio_timestamp(sys);
}

/* -------------------------------------------------------------------------
 * Debug counter reset
 * ------------------------------------------------------------------------- */

static void gmaster_reset_debug_counters(
    gmaster_t *sys
)
{
    if (!sys) {
        return;
    }

    sys->debug_bus_reads = 0;
    sys->debug_bus_writes = 0;

    sys->debug_cart_reads = 0;
    sys->debug_ram_writes = 0;

    sys->debug_port_writes = 0;
    sys->debug_portc_writes = 0;

    sys->debug_lcd0_writes = 0;
    sys->debug_lcd1_writes = 0;

    sys->debug_last_read_addr = 0;
    sys->debug_last_write_addr = 0;

    sys->debug_last_port = 0;
    sys->debug_last_port_data = 0;

    sys->debug_speaker_toggles = 0;
    sys->debug_speaker_level = 0;
    sys->debug_speaker_period_valid = false;

    sys->debug_last_speaker_cycle = 0;
    sys->debug_min_speaker_period = 0;
    sys->debug_max_speaker_period = 0;

    sys->debug_speaker_period_total = 0;
    sys->debug_speaker_period_samples = 0;
}

/* -------------------------------------------------------------------------
 * Speaker transition instrumentation
 * ------------------------------------------------------------------------- */

static void gmaster_update_speaker(
    gmaster_t *sys,
    uint8_t speaker_level
)
{
    uint32_t now;
    uint32_t period;

    if (!sys) {
        return;
    }

    speaker_level =
        speaker_level ? 1u : 0u;

    now =
        gmaster_audio_timestamp(sys);

    if (speaker_level !=
        sys->debug_speaker_level) {
        sys->debug_speaker_toggles++;

        if (sys->debug_speaker_period_valid) {
            /*
             * Unsigned subtraction intentionally handles normal uint32_t
             * timestamp wraparound.
             */
            period =
                now -
                sys->debug_last_speaker_cycle;

            if (period > 0) {
                if (sys->debug_min_speaker_period == 0 ||
                    period <
                    sys->debug_min_speaker_period) {
                    sys->debug_min_speaker_period =
                        period;
                }

                if (period >
                    sys->debug_max_speaker_period) {
                    sys->debug_max_speaker_period =
                        period;
                }

                sys->debug_speaker_period_total +=
                    period;

                sys->debug_speaker_period_samples++;
            }
        } else {
            sys->debug_speaker_period_valid =
                true;
        }

        sys->debug_last_speaker_cycle =
            now;

        sys->debug_speaker_level =
            speaker_level;
    }

    audio_synth_set_level(
        &sys->audio,
        speaker_level,
        now
    );
}

/* -------------------------------------------------------------------------
 * Memory read bus
 * ------------------------------------------------------------------------- */

static uint8_t gmaster_bus_read(
    void *user,
    uint16_t addr
)
{
    gmaster_t *sys =
        (gmaster_t *)user;

    if (!sys) {
        return 0xFF;
    }

    sys->debug_bus_reads++;
    sys->debug_last_read_addr = addr;

    if (addr < 0x1000) {
        if (!sys->bios_loaded) {
            return 0xFF;
        }

        return sys->bios_rom[addr];
    }

    if (addr < 0x4000) {
        return 0xFF;
    }

    if (addr <= 0x7FFF) {
        uint8_t data = 0;
        uint16_t offset =
            addr & 0x07FF;

        if (sys->chipsel & 0x01) {
            data |=
                sys->ext_ram[offset];
        }

        if (sys->chipsel & 0x02) {
            data |=
                sed1520_read(
                    &sys->lcd[0],
                    offset & 1
                );
        }

        if (sys->chipsel & 0x04) {
            data |=
                sed1520_read(
                    &sys->lcd[1],
                    offset & 1
                );
        }

        return data;
    }

    if (addr < 0xFF00) {
        if (sys->cart_rom &&
            sys->cart_loaded &&
            sys->cart_size > 0) {
            size_t offset;

            sys->debug_cart_reads++;

            offset =
                ((size_t)addr - 0x8000u) %
                sys->cart_size;

            return sys->cart_rom[offset];
        }

        return 0xFF;
    }

    return sys->mcu_ram[
        addr & 0x00FF
    ];
}

/* -------------------------------------------------------------------------
 * Memory write bus
 * ------------------------------------------------------------------------- */

static void gmaster_bus_write(
    void *user,
    uint16_t addr,
    uint8_t data
)
{
    gmaster_t *sys =
        (gmaster_t *)user;

    if (!sys) {
        return;
    }

    sys->debug_bus_writes++;
    sys->debug_last_write_addr = addr;

    if (addr >= 0x4000 &&
        addr <= 0x7FFF) {
        uint16_t offset =
            addr & 0x07FF;

        uint8_t register_select =
            (uint8_t)(offset & 1);

        if (sys->chipsel & 0x01) {
            sys->debug_ram_writes++;

            sys->ext_ram[offset] =
                data;
        }

        if (sys->chipsel & 0x02) {
            sys->debug_lcd0_writes++;

            sed1520_write(
                &sys->lcd[0],
                register_select,
                data
            );
        }

        if (sys->chipsel & 0x04) {
            sys->debug_lcd1_writes++;

            sed1520_write(
                &sys->lcd[1],
                register_select,
                data
            );
        }

        return;
    }

    if (addr >= 0xFF00) {
        sys->mcu_ram[
            addr & 0x00FF
        ] = data;
    }
}

/* -------------------------------------------------------------------------
 * I/O port read dispatcher
 * ------------------------------------------------------------------------- */

static uint8_t gmaster_port_read(
    void *user,
    uint8_t port
)
{
    gmaster_t *sys =
        (gmaster_t *)user;

    if (!sys) {
        return 0xFF;
    }

    if (port == UPD7810_PORTA) {
        return sys->inputs;
    }

    return 0xFF;
}

/* -------------------------------------------------------------------------
 * I/O port write dispatcher
 * ------------------------------------------------------------------------- */

static void gmaster_port_write(
    void *user,
    uint8_t port,
    uint8_t data
)
{
    gmaster_t *sys =
        (gmaster_t *)user;

    if (!sys) {
        return;
    }

    sys->debug_port_writes++;
    sys->debug_last_port = port;
    sys->debug_last_port_data = data;

    if (port == UPD7810_PORTC) {
        uint8_t speaker_level;

        sys->debug_portc_writes++;

        /*
         * bit 0: external RAM chip select
         * bit 1: LCD controller 0 chip select
         * bit 2: LCD controller 1 chip select
         * bit 4: one-bit speaker output
         */
        sys->chipsel =
            data & 0x07;

        speaker_level =
            (uint8_t)(
                (data >> 4) & 1
            );

        gmaster_update_speaker(
            sys,
            speaker_level
        );
    }
}

/* -------------------------------------------------------------------------
 * System creation and destruction
 * ------------------------------------------------------------------------- */

gmaster_t *gmaster_create(void)
{
    gmaster_t *sys;

    sys =
        (gmaster_t *)calloc(
            1,
            sizeof(gmaster_t)
        );

    if (!sys) {
        return NULL;
    }

    sys->inputs = 0xFF;
    sys->chipsel = 0;

    upd78c11_init(
        &sys->cpu,
        sys,
        gmaster_bus_read,
        gmaster_bus_write,
        gmaster_port_read,
        gmaster_port_write
    );

    sed1520_init(
        &sys->lcd[0]
    );

    sed1520_init(
        &sys->lcd[1]
    );

    audio_synth_init(
        &sys->audio,
        48000,
        GMASTER_CPU_CLOCK
    );

    gmaster_reset_debug_counters(
        sys
    );

    gmaster_rebase_audio_timestamp(
        sys
    );

    return sys;
}

void gmaster_destroy(
    gmaster_t *sys
)
{
    if (!sys) {
        return;
    }

    gmaster_unload_cart(sys);

    free(sys);
}

/* -------------------------------------------------------------------------
 * Reset
 * ------------------------------------------------------------------------- */

void gmaster_reset(
    gmaster_t *sys
)
{
    if (!sys) {
        return;
    }

    memset(
        sys->ext_ram,
        0,
        sizeof(sys->ext_ram)
    );

    memset(
        sys->mcu_ram,
        0,
        sizeof(sys->mcu_ram)
    );

    memset(
        sys->frame_buffer,
        0,
        sizeof(sys->frame_buffer)
    );

    sys->chipsel = 0;
    sys->inputs = 0xFF;
    sys->frame_cycles = 0;

    upd78c11_reset(
        &sys->cpu
    );

    sed1520_reset(
        &sys->lcd[0]
    );

    sed1520_reset(
        &sys->lcd[1]
    );

    audio_synth_reset(
        &sys->audio
    );

    gmaster_reset_debug_counters(
        sys
    );

    gmaster_rebase_audio_timestamp(
        sys
    );
}

/* -------------------------------------------------------------------------
 * BIOS loading
 * ------------------------------------------------------------------------- */

gmaster_err_t gmaster_load_bios_file(
    gmaster_t *sys,
    const char *bios_path
)
{
    FILE *file;
    long file_size;
    size_t bytes_read;
    uint32_t crc;

    if (!sys || !bios_path) {
        return GMASTER_ERR_INVALID_ARG;
    }

    file = fopen(
        bios_path,
        "rb"
    );

    if (!file) {
        snprintf(
            sys->error_msg,
            sizeof(sys->error_msg),
            "Missing official Hartung BIOS file at: %s\n"
            "Please supply d78c11agf_e19.u1 (4096 bytes).",
            bios_path
        );

        sys->bios_loaded = false;

        return GMASTER_ERR_BIOS_MISSING;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);

        sys->bios_loaded = false;

        snprintf(
            sys->error_msg,
            sizeof(sys->error_msg),
            "Failed to determine BIOS file size."
        );

        return GMASTER_ERR_BIOS_MISSING;
    }

    file_size = ftell(file);

    if (file_size != GMASTER_BIOS_SIZE) {
        fclose(file);

        sys->bios_loaded = false;

        snprintf(
            sys->error_msg,
            sizeof(sys->error_msg),
            "Invalid BIOS file size: %ld bytes "
            "(expected %d bytes).",
            file_size,
            GMASTER_BIOS_SIZE
        );

        return GMASTER_ERR_BIOS_MISSING;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);

        sys->bios_loaded = false;

        return GMASTER_ERR_BIOS_MISSING;
    }

    bytes_read = fread(
        sys->bios_rom,
        1,
        GMASTER_BIOS_SIZE,
        file
    );

    fclose(file);

    if (bytes_read != GMASTER_BIOS_SIZE) {
        sys->bios_loaded = false;

        snprintf(
            sys->error_msg,
            sizeof(sys->error_msg),
            "Failed to read complete BIOS file."
        );

        return GMASTER_ERR_BIOS_MISSING;
    }

    crc = calc_crc32(
        sys->bios_rom,
        GMASTER_BIOS_SIZE
    );

    if (crc != GMASTER_BIOS_CRC32) {
        sys->bios_loaded = false;

        snprintf(
            sys->error_msg,
            sizeof(sys->error_msg),
            "Invalid BIOS CRC32: %08lX "
            "(expected %08lX).",
            (unsigned long)crc,
            (unsigned long)GMASTER_BIOS_CRC32
        );

        return GMASTER_ERR_BIOS_MISSING;
    }

    sys->bios_loaded = true;
    sys->error_msg[0] = '\0';

    return GMASTER_OK;
}

gmaster_err_t gmaster_load_bios_buffer(
    gmaster_t *sys,
    const uint8_t *data,
    size_t size
)
{
    uint32_t crc;

    if (!sys || !data) {
        return GMASTER_ERR_INVALID_ARG;
    }

    if (size != GMASTER_BIOS_SIZE) {
        sys->bios_loaded = false;
        return GMASTER_ERR_BIOS_MISSING;
    }

    crc = calc_crc32(
        data,
        size
    );

    if (crc != GMASTER_BIOS_CRC32) {
        sys->bios_loaded = false;
        return GMASTER_ERR_BIOS_MISSING;
    }

    memcpy(
        sys->bios_rom,
        data,
        GMASTER_BIOS_SIZE
    );

    sys->bios_loaded = true;
    sys->error_msg[0] = '\0';

    return GMASTER_OK;
}

/* -------------------------------------------------------------------------
 * Cartridge loading
 * ------------------------------------------------------------------------- */

gmaster_err_t gmaster_load_cart_file(
    gmaster_t *sys,
    const char *cart_path
)
{
    FILE *file;
    long file_size;
    uint8_t *buffer;
    size_t bytes_read;

    if (!sys || !cart_path) {
        return GMASTER_ERR_INVALID_ARG;
    }

    file = fopen(
        cart_path,
        "rb"
    );

    if (!file) {
        return GMASTER_ERR_ROM_INVALID;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return GMASTER_ERR_ROM_INVALID;
    }

    file_size = ftell(file);

    if (file_size <= 0 ||
        file_size > GMASTER_MAX_ROM_SIZE) {
        fclose(file);
        return GMASTER_ERR_ROM_INVALID;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return GMASTER_ERR_ROM_INVALID;
    }

    buffer =
        (uint8_t *)malloc(
            (size_t)file_size
        );

    if (!buffer) {
        fclose(file);
        return GMASTER_ERR_MEM_ALLOC;
    }

    bytes_read = fread(
        buffer,
        1,
        (size_t)file_size,
        file
    );

    fclose(file);

    if (bytes_read !=
        (size_t)file_size) {
        free(buffer);
        return GMASTER_ERR_ROM_INVALID;
    }

    gmaster_unload_cart(sys);

    sys->cart_rom = buffer;
    sys->cart_size = (size_t)file_size;
    sys->cart_loaded = true;

    gmaster_reset(sys);

    return GMASTER_OK;
}

gmaster_err_t gmaster_load_cart_buffer(
    gmaster_t *sys,
    const uint8_t *data,
    size_t size
)
{
    uint8_t *buffer;

    if (!sys || !data) {
        return GMASTER_ERR_INVALID_ARG;
    }

    if (size == 0 ||
        size > GMASTER_MAX_ROM_SIZE) {
        return GMASTER_ERR_ROM_INVALID;
    }

    buffer =
        (uint8_t *)malloc(size);

    if (!buffer) {
        return GMASTER_ERR_MEM_ALLOC;
    }

    memcpy(
        buffer,
        data,
        size
    );

    gmaster_unload_cart(sys);

    sys->cart_rom = buffer;
    sys->cart_size = size;
    sys->cart_loaded = true;

    gmaster_reset(sys);

    return GMASTER_OK;
}

void gmaster_unload_cart(
    gmaster_t *sys
)
{
    if (!sys) {
        return;
    }

    if (sys->cart_rom) {
        free(sys->cart_rom);
        sys->cart_rom = NULL;
    }

    sys->cart_size = 0;
    sys->cart_loaded = false;
}

/* -------------------------------------------------------------------------
 * Input
 * ------------------------------------------------------------------------- */

void gmaster_set_inputs(
    gmaster_t *sys,
    uint8_t button_mask
)
{
    if (!sys) {
        return;
    }

    sys->inputs =
        (uint8_t)(~button_mask);
}

/* -------------------------------------------------------------------------
 * Frame execution
 * ------------------------------------------------------------------------- */

void gmaster_run_frame(
    gmaster_t *sys
)
{
    if (!sys ||
        !sys->bios_loaded) {
        return;
    }

    sys->frame_cycles = 0;

    while (sys->frame_cycles <
           GMASTER_CYCLES_PER_FRAME) {
        int remaining;
        int slice;
        int executed;

        remaining =
            GMASTER_CYCLES_PER_FRAME -
            (int)sys->frame_cycles;

        slice =
            remaining > 256
                ? 256
                : remaining;

        executed =
            upd78c11_execute(
                &sys->cpu,
                slice
            );

        if (executed <= 0) {
            break;
        }

        sys->frame_cycles +=
            (uint32_t)executed;

        audio_synth_advance(
            &sys->audio,
            gmaster_audio_timestamp(sys)
        );
    }

    sed1520_render(
        &sys->lcd[0],
        sys->frame_buffer,
        0
    );

    sed1520_render(
        &sys->lcd[1],
        sys->frame_buffer,
        32
    );
}

/* -------------------------------------------------------------------------
 * Video
 * ------------------------------------------------------------------------- */

const uint8_t *gmaster_get_framebuffer(
    const gmaster_t *sys
)
{
    if (!sys) {
        return NULL;
    }

    return sys->frame_buffer;
}

void gmaster_render_rgb32(
    const gmaster_t *sys,
    uint32_t *destination,
    size_t pitch,
    gmaster_palette_t palette
)
{
    uint32_t background;
    uint32_t foreground;
    size_t pitch_pixels;
    int y;
    int x;

    if (!sys ||
        !destination ||
        pitch <
            GMASTER_SCREEN_WIDTH *
            sizeof(uint32_t)) {
        return;
    }

    if (palette >=
        GMASTER_PALETTE_COUNT) {
        palette =
            GMASTER_PALETTE_ORIGINAL;
    }

    background =
        s_palettes[palette][0];

    foreground =
        s_palettes[palette][1];

    pitch_pixels =
        pitch / sizeof(uint32_t);

    for (y = 0;
         y < GMASTER_SCREEN_HEIGHT;
         y++) {
        const uint8_t *source_row =
            &sys->frame_buffer[
                y *
                GMASTER_SCREEN_WIDTH
            ];

        uint32_t *destination_row =
            &destination[
                y * pitch_pixels
            ];

        for (x = 0;
             x < GMASTER_SCREEN_WIDTH;
             x++) {
            destination_row[x] =
                source_row[x]
                    ? foreground
                    : background;
        }

        for (; x < (int)pitch_pixels; x++) {
            destination_row[x] = 0;
        }
    }
}

/* -------------------------------------------------------------------------
 * Audio
 * ------------------------------------------------------------------------- */

uint32_t gmaster_read_audio(
    gmaster_t *sys,
    int16_t *destination,
    uint32_t max_samples
)
{
    static uint64_t audio_read_number = 0;
    uint32_t count;

    if (!sys ||
        !destination ||
        max_samples == 0) {
        return 0;
    }

    count =
        audio_synth_read_samples(
            &sys->audio,
            destination,
            max_samples
        );
	/*
    if (audio_read_number < 10 ||
        (audio_read_number % 300) == 0) {
        gmaster_trace_speaker(
            sys,
            audio_read_number
        );
    }
	*/
    audio_read_number++;

    return count;
}

/* -------------------------------------------------------------------------
 * Error reporting
 * ------------------------------------------------------------------------- */

const char *gmaster_get_error(
    const gmaster_t *sys
)
{
    if (!sys) {
        return
            "Invalid Game Master system instance.";
    }

    return sys->error_msg;
}

/* -------------------------------------------------------------------------
 * Save states
 * ------------------------------------------------------------------------- */

#define GMASTER_STATE_MAGIC 0x474D5354u
#define GMASTER_STATE_VER   2u

typedef struct {
    uint32_t magic;
    uint32_t version;

    uint32_t chipsel;
    uint32_t inputs;

    upd78c11_t cpu;
    sed1520_t lcd[2];

    uint8_t ext_ram[
        GMASTER_RAM_SIZE
    ];

    uint8_t mcu_ram[
        GMASTER_MCU_RAM_SIZE
    ];
} gmaster_state_raw_t;

size_t gmaster_state_size(void)
{
    return sizeof(gmaster_state_raw_t);
}

bool gmaster_save_state(
    const gmaster_t *sys,
    void *destination,
    size_t max_size
)
{
    gmaster_state_raw_t raw;

    if (!sys ||
        !destination ||
        max_size < sizeof(raw)) {
        return false;
    }

    memset(
        &raw,
        0,
        sizeof(raw)
    );

    raw.magic =
        GMASTER_STATE_MAGIC;

    raw.version =
        GMASTER_STATE_VER;

    raw.chipsel =
        sys->chipsel;

    raw.inputs =
        sys->inputs;

    memcpy(
        &raw.cpu,
        &sys->cpu,
        sizeof(raw.cpu)
    );

    memcpy(
        &raw.lcd[0],
        &sys->lcd[0],
        sizeof(raw.lcd[0])
    );

    memcpy(
        &raw.lcd[1],
        &sys->lcd[1],
        sizeof(raw.lcd[1])
    );

    memcpy(
        raw.ext_ram,
        sys->ext_ram,
        sizeof(raw.ext_ram)
    );

    memcpy(
        raw.mcu_ram,
        sys->mcu_ram,
        sizeof(raw.mcu_ram)
    );

    /*
     * RetroArch is not required to provide a buffer aligned for
     * gmaster_state_raw_t. Copy the completed state as raw bytes rather
     * than accessing the frontend buffer through a structure pointer.
     */
    memcpy(
        destination,
        &raw,
        sizeof(raw)
    );

    return true;
}

bool gmaster_load_state(
    gmaster_t *sys,
    const void *source,
    size_t size
)
{
    gmaster_state_raw_t raw;

    void *user_data;

    upd_read_byte_fn read_byte;
    upd_write_byte_fn write_byte;
    upd_read_port_fn read_port;
    upd_write_port_fn write_port;

    if (!sys ||
        !source ||
        size < sizeof(raw)) {
        return false;
    }

    /*
     * Copy the frontend buffer into naturally aligned local storage before
     * reading any multi-byte structure members.
     */
    memcpy(
        &raw,
        source,
        sizeof(raw)
    );

    if (raw.magic != GMASTER_STATE_MAGIC ||
        raw.version != GMASTER_STATE_VER) {
        return false;
    }

    /*
     * Function pointers and user_data are valid only for the current core
     * process. Preserve them before restoring the serialized CPU state.
     */
    user_data =
        sys->cpu.user_data;

    read_byte =
        sys->cpu.read_byte;

    write_byte =
        sys->cpu.write_byte;

    read_port =
        sys->cpu.read_port;

    write_port =
        sys->cpu.write_port;

    memcpy(
        &sys->cpu,
        &raw.cpu,
        sizeof(sys->cpu)
    );

    sys->cpu.user_data =
        user_data;

    sys->cpu.read_byte =
        read_byte;

    sys->cpu.write_byte =
        write_byte;

    sys->cpu.read_port =
        read_port;

    sys->cpu.write_port =
        write_port;

    sys->chipsel =
        (uint8_t)raw.chipsel;

    sys->inputs =
        (uint8_t)raw.inputs;

    memcpy(
        &sys->lcd[0],
        &raw.lcd[0],
        sizeof(sys->lcd[0])
    );

    memcpy(
        &sys->lcd[1],
        &raw.lcd[1],
        sizeof(sys->lcd[1])
    );

    memcpy(
        sys->ext_ram,
        raw.ext_ram,
        sizeof(sys->ext_ram)
    );

    memcpy(
        sys->mcu_ram,
        raw.mcu_ram,
        sizeof(sys->mcu_ram)
    );

    /*
     * Audio samples and filter history are not serialized. Reinitialize the
     * synthesizer and align its timestamp with the restored CPU cycle count.
     */
    audio_synth_reset(
        &sys->audio
    );

    gmaster_reset_debug_counters(
        sys
    );

    gmaster_rebase_audio_timestamp(
        sys
    );

    /*
     * Re-emit the current Port C state so chip-select and speaker state are
     * synchronized after loading.
     */
    gmaster_port_write(
        sys,
        UPD7810_PORTC,
        sys->cpu.pc_out
    );

    return true;
}