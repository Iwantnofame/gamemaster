/**
 * @file gmaster.h
 * @brief Hartung Game Master emulator core definitions & public interface.
 *
 * Provides a clean, decoupled, battery-friendly emulation engine for the
 * Hartung Game Master handheld system, optimized for Miyoo Mini Plus
 * (OnionOS) and Libretro frontends.
 */

#ifndef GMASTER_H
#define GMASTER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "upd78c11.h"
#include "sed1520.h"
#include "audio_filter.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * System constants
 * ------------------------------------------------------------------------- */

#define GMASTER_SCREEN_WIDTH      61
#define GMASTER_SCREEN_HEIGHT     64
#define GMASTER_PADDED_WIDTH      64

#define GMASTER_OSCILLATOR_CLOCK 12000000
#define GMASTER_CPU_CLOCK        (GMASTER_OSCILLATOR_CLOCK / 3)

#define GMASTER_FPS              60
#define GMASTER_CYCLES_PER_FRAME \
    (GMASTER_CPU_CLOCK / GMASTER_FPS)

#define GMASTER_BIOS_SIZE         4096
#define GMASTER_RAM_SIZE          2048
#define GMASTER_MCU_RAM_SIZE      256
#define GMASTER_MAX_ROM_SIZE      (128 * 1024)

/* Standard BIOS CRC32 */
#define GMASTER_BIOS_CRC32        0x05CC45E5u

/* -------------------------------------------------------------------------
 * Input button masks
 * ------------------------------------------------------------------------- */

/*
 * The frontend passes active-high button states.
 * The emulated hardware receives active-low button states.
 */

#define GMASTER_BTN_RIGHT   (1u << 0)
#define GMASTER_BTN_LEFT    (1u << 1)
#define GMASTER_BTN_DOWN    (1u << 2)
#define GMASTER_BTN_UP      (1u << 3)
#define GMASTER_BTN_B       (1u << 4)
#define GMASTER_BTN_A       (1u << 5)
#define GMASTER_BTN_SELECT  (1u << 6)
#define GMASTER_BTN_START   (1u << 7)

/* -------------------------------------------------------------------------
 * Palette options
 * ------------------------------------------------------------------------- */

typedef enum {
    GMASTER_PALETTE_ORIGINAL = 0,
    GMASTER_PALETTE_BW,
    GMASTER_PALETTE_AMBER,
    GMASTER_PALETTE_CYAN,
    GMASTER_PALETTE_COUNT
} gmaster_palette_t;

/* -------------------------------------------------------------------------
 * Status and return codes
 * ------------------------------------------------------------------------- */

typedef enum {
    GMASTER_OK = 0,

    GMASTER_ERR_BIOS_MISSING = -1,
    GMASTER_ERR_ROM_INVALID  = -2,
    GMASTER_ERR_MEM_ALLOC    = -3,
    GMASTER_ERR_INVALID_ARG  = -4
} gmaster_err_t;

/* -------------------------------------------------------------------------
 * Hartung Game Master system instance
 * ------------------------------------------------------------------------- */

typedef struct {
    /* ---------------------------------------------------------------------
     * CPU core
     * --------------------------------------------------------------------- */

    upd78c11_t cpu;

    /* ---------------------------------------------------------------------
     * Memory
     * --------------------------------------------------------------------- */

    uint8_t bios_rom[GMASTER_BIOS_SIZE];
    uint8_t ext_ram[GMASTER_RAM_SIZE];
    uint8_t mcu_ram[GMASTER_MCU_RAM_SIZE];

    uint8_t *cart_rom;
    size_t cart_size;

    bool bios_loaded;
    bool cart_loaded;

    /* ---------------------------------------------------------------------
     * Bus and I/O state
     * --------------------------------------------------------------------- */

    /*
     * Port C chip-select bits:
     *
     * bit 0: external RAM
     * bit 1: LCD controller 0
     * bit 2: LCD controller 1
     */
    uint8_t chipsel;

    /*
     * Current hardware-facing input state.
     *
     * The emulated hardware uses active-low button inputs.
     */
    uint8_t inputs;

    /* ---------------------------------------------------------------------
     * Debug and instrumentation counters
     * --------------------------------------------------------------------- */

    uint64_t debug_bus_reads;
    uint64_t debug_bus_writes;

    uint64_t debug_cart_reads;
    uint64_t debug_ram_writes;

    uint64_t debug_port_writes;
    uint64_t debug_portc_writes;

    uint64_t debug_lcd0_writes;
    uint64_t debug_lcd1_writes;

    uint16_t debug_last_read_addr;
    uint16_t debug_last_write_addr;

    uint8_t debug_last_port;
    uint8_t debug_last_port_data;

    /* ---------------------------------------------------------------------
     * Speaker instrumentation
     * --------------------------------------------------------------------- */

    /*
     * Number of actual Port C bit-4 transitions.
     *
     * Repeated Port C writes that do not change bit 4 are not counted.
     */
    uint64_t debug_speaker_toggles;

    /*
     * Last observed Port C bit-4 level.
     *
     * Valid values are zero or one.
     */
    uint8_t debug_speaker_level;

    /*
     * Indicates whether debug_last_speaker_cycle contains a valid previous
     * transition timestamp.
     *
     * This prevents the first speaker transition after reset from being
     * treated as a valid period measurement.
     */
    bool debug_speaker_period_valid;

    /*
     * Continuous CPU timestamp of the most recent speaker transition.
     *
     * This uses the low 32 bits of cpu.total_cycles, matching the timestamp
     * supplied to the audio synthesizer.
     */
    uint32_t debug_last_speaker_cycle;

    /*
     * Smallest nonzero interval, in emulated CPU cycles, observed between
     * consecutive speaker transitions.
     *
     * Zero means that no valid period has been measured yet.
     */
    uint32_t debug_min_speaker_period;

    /*
     * Largest interval, in emulated CPU cycles, observed between consecutive
     * speaker transitions.
     *
     * Zero means that no valid period has been measured yet.
     */
    uint32_t debug_max_speaker_period;

    /*
     * Sum of all measured transition intervals.
     *
     * This supports calculation of the average transition period without
     * losing useful precision over longer test runs.
     */
    uint64_t debug_speaker_period_total;

    /*
     * Number of valid transition periods included in
     * debug_speaker_period_total.
     */
    uint64_t debug_speaker_period_samples;

    /* ---------------------------------------------------------------------
     * Display controllers
     * --------------------------------------------------------------------- */

    /*
     * lcd[0] renders rows 0 through 31.
     * lcd[1] renders rows 32 through 63.
     */
    sed1520_t lcd[2];

    /*
     * One byte per pixel:
     *
     * 0 = background
     * 1 = foreground
     */
    uint8_t frame_buffer[
        GMASTER_SCREEN_WIDTH *
        GMASTER_SCREEN_HEIGHT
    ];

    /* ---------------------------------------------------------------------
     * Audio synthesizer
     * --------------------------------------------------------------------- */

    audio_synth_t audio;

    /* ---------------------------------------------------------------------
     * Frame timing
     * --------------------------------------------------------------------- */

    uint32_t frame_cycles;

    /* ---------------------------------------------------------------------
     * Error reporting
     * --------------------------------------------------------------------- */

    char error_msg[256];
} gmaster_t;

/* -------------------------------------------------------------------------
 * Lifecycle
 * ------------------------------------------------------------------------- */

gmaster_t *gmaster_create(void);

void gmaster_destroy(
    gmaster_t *sys
);

void gmaster_reset(
    gmaster_t *sys
);

/* -------------------------------------------------------------------------
 * BIOS loading
 * ------------------------------------------------------------------------- */

gmaster_err_t gmaster_load_bios_file(
    gmaster_t *sys,
    const char *bios_path
);

gmaster_err_t gmaster_load_bios_buffer(
    gmaster_t *sys,
    const uint8_t *data,
    size_t size
);

/* -------------------------------------------------------------------------
 * Cartridge loading
 * ------------------------------------------------------------------------- */

gmaster_err_t gmaster_load_cart_file(
    gmaster_t *sys,
    const char *cart_path
);

gmaster_err_t gmaster_load_cart_buffer(
    gmaster_t *sys,
    const uint8_t *data,
    size_t size
);

void gmaster_unload_cart(
    gmaster_t *sys
);

/* -------------------------------------------------------------------------
 * Input
 * ------------------------------------------------------------------------- */

void gmaster_set_inputs(
    gmaster_t *sys,
    uint8_t button_mask
);

/* -------------------------------------------------------------------------
 * Execution
 * ------------------------------------------------------------------------- */

/*
 * Execute one nominal 60 Hz frame.
 */
void gmaster_run_frame(
    gmaster_t *sys
);

/* -------------------------------------------------------------------------
 * Video
 * ------------------------------------------------------------------------- */

const uint8_t *gmaster_get_framebuffer(
    const gmaster_t *sys
);

void gmaster_render_rgb32(
    const gmaster_t *sys,
    uint32_t *destination,
    size_t pitch,
    gmaster_palette_t palette
);

/* -------------------------------------------------------------------------
 * Audio
 * ------------------------------------------------------------------------- */

uint32_t gmaster_read_audio(
    gmaster_t *sys,
    int16_t *destination,
    uint32_t max_samples
);

/* -------------------------------------------------------------------------
 * Save states
 * ------------------------------------------------------------------------- */

size_t gmaster_state_size(void);

bool gmaster_save_state(
    const gmaster_t *sys,
    void *destination,
    size_t max_size
);

bool gmaster_load_state(
    gmaster_t *sys,
    const void *source,
    size_t size
);

/* -------------------------------------------------------------------------
 * Error reporting
 * ------------------------------------------------------------------------- */

const char *gmaster_get_error(
    const gmaster_t *sys
);

#ifdef __cplusplus
}
#endif

#endif /* GMASTER_H */