/**
 * @file libretro.c
 * @brief Libretro frontend for the Hartung Game Master emulator.
 */

#include "libretro.h"
#include "gmaster.h"

#include <stdbool.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static gmaster_t *s_gmaster = NULL;

static uint32_t s_frame_buffer[
    GMASTER_PADDED_WIDTH * GMASTER_SCREEN_HEIGHT
];

static int16_t s_audio_mono[1024];
static int16_t s_audio_stereo[2048];

static retro_environment_t s_environ_cb = NULL;
static retro_video_refresh_t s_video_cb = NULL;
static retro_audio_sample_t s_audio_cb = NULL;
static retro_audio_sample_batch_t s_audio_batch_cb = NULL;
static retro_input_poll_t s_input_poll_cb = NULL;
static retro_input_state_t s_input_state_cb = NULL;
static retro_log_printf_t s_log_cb = NULL;

static gmaster_palette_t s_palette = GMASTER_PALETTE_ORIGINAL;
static char s_system_dir[512] = { 0 };

static uint64_t s_frame_number = 0;
static uint32_t s_last_lit_pixels = 0;
static uint8_t s_previous_buttons = 0xFF;
static bool s_retro_run_entered = false;

/* -------------------------------------------------------------------------
 * Debugging / Logging configuration
 * Set s_debug = true to enable logging, or false for zero runtime logging.
 * ------------------------------------------------------------------------- */
static bool s_debug = false;

static void direct_trace(
    const char *format,
    ...
)
{
    FILE *file;
    va_list args;

    if (!s_debug) {
        return;
    }

    file = fopen(
        "/mnt/SDCARD/gmaster_core_trace.log",
        "a"
    );

    if (!file) {
        return;
    }

    va_start(
        args,
        format
    );

    vfprintf(
        file,
        format,
        args
    );

    va_end(
        args
    );

    fputc(
        '\n',
        file
    );

    fflush(
        file
    );

    fclose(
        file
    );
}

/* -------------------------------------------------------------------------
 * RetroArch logging
 * ------------------------------------------------------------------------- */

static void log_msg(enum retro_log_level level, const char *format, ...)
{
    char buffer[1024];
    va_list args;

    if (!s_debug) {
        return;
    }

    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    buffer[sizeof(buffer) - 1] = '\0';

    if (s_log_cb) {
        s_log_cb(level, "[GMaster] %s\n", buffer);
    } else {
        fprintf(stderr, "[GMaster] %s\n", buffer);
        fflush(stderr);
    }
}

static void log_rom_preview(const uint8_t *data, size_t size)
{
    char line[256];
    size_t preview_size;
    size_t offset;
    size_t i;

    if (!data || size == 0) {
        log_msg(RETRO_LOG_ERROR, "Cannot preview empty ROM data");
        return;
    }

    preview_size = size < 32 ? size : 32;
    offset = 0;
    line[0] = '\0';

    for (i = 0; i < preview_size; i++) {
        int written;

        written = snprintf(
            line + offset,
            sizeof(line) - offset,
            "%02X%s",
            data[i],
            (i + 1 < preview_size) ? " " : ""
        );

        if (written < 0 ||
            (size_t)written >= sizeof(line) - offset) {
            break;
        }

        offset += (size_t)written;
    }

    log_msg(
        RETRO_LOG_INFO,
        "First %lu ROM bytes: %s",
        (unsigned long)preview_size,
        line
    );
}

static uint32_t calculate_rom_fingerprint(
    const uint8_t *data,
    size_t size
)
{
    uint32_t hash = 2166136261u;
    size_t i;

    if (!data) {
        return 0;
    }

    for (i = 0; i < size; i++) {
        hash ^= data[i];
        hash *= 16777619u;
    }

    return hash;
}

/* -------------------------------------------------------------------------
 * Core options
 * ------------------------------------------------------------------------- */

static void update_variables(void)
{
    struct retro_variable variable = {
        "gmaster_palette",
        NULL
    };

    if (!s_environ_cb) {
        return;
    }

    if (!s_environ_cb(
            RETRO_ENVIRONMENT_GET_VARIABLE,
            &variable
        )) {
        return;
    }

    if (!variable.value) {
        return;
    }

    if (!strcmp(variable.value, "pea_green")) {
        s_palette = GMASTER_PALETTE_ORIGINAL;
    } else if (!strcmp(variable.value, "pocket_bw")) {
        s_palette = GMASTER_PALETTE_BW;
    } else if (!strcmp(variable.value, "amber")) {
        s_palette = GMASTER_PALETTE_AMBER;
    } else if (!strcmp(variable.value, "cyan")) {
        s_palette = GMASTER_PALETTE_CYAN;
    } else {
        s_palette = GMASTER_PALETTE_ORIGINAL;

        log_msg(
            RETRO_LOG_WARN,
            "Unknown palette option: %s",
            variable.value
        );
    }

    log_msg(
        RETRO_LOG_INFO,
        "Palette selected: %s",
        variable.value
    );
}

/* -------------------------------------------------------------------------
 * Callback registration
 * ------------------------------------------------------------------------- */

void retro_set_environment(retro_environment_t callback)
{
    struct retro_log_callback logging;

    static const struct retro_variable variables[] = {
        {
            "gmaster_palette",
            "Color Palette; pea_green|pocket_bw|amber|cyan"
        },
        {
            NULL,
            NULL
        }
    };

    s_environ_cb = callback;
    s_log_cb = NULL;

    memset(&logging, 0, sizeof(logging));

    if (callback &&
        callback(RETRO_ENVIRONMENT_GET_LOG_INTERFACE, &logging) &&
        logging.log) {
        s_log_cb = logging.log;
    }

    if (callback) {
        callback(
            RETRO_ENVIRONMENT_SET_VARIABLES,
            (void *)variables
        );
    }

    log_msg(
        RETRO_LOG_INFO,
        "Environment callback registered"
    );

    direct_trace(
        "retro_set_environment completed"
    );
}

void retro_set_video_refresh(retro_video_refresh_t callback)
{
    s_video_cb = callback;
}

void retro_set_audio_sample(retro_audio_sample_t callback)
{
    s_audio_cb = callback;
}

void retro_set_audio_sample_batch(
    retro_audio_sample_batch_t callback
)
{
    s_audio_batch_cb = callback;
}

void retro_set_input_poll(retro_input_poll_t callback)
{
    s_input_poll_cb = callback;
}

void retro_set_input_state(retro_input_state_t callback)
{
    s_input_state_cb = callback;
}

/* -------------------------------------------------------------------------
 * Initialization
 * ------------------------------------------------------------------------- */

void retro_init(void)
{
    const char *directory = NULL;

    s_frame_number = 0;
    s_last_lit_pixels = 0;
    s_previous_buttons = 0xFF;
    s_retro_run_entered = false;

    memset(s_frame_buffer, 0, sizeof(s_frame_buffer));
    memset(s_audio_mono, 0, sizeof(s_audio_mono));
    memset(s_audio_stereo, 0, sizeof(s_audio_stereo));

    if (s_environ_cb &&
        s_environ_cb(
            RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY,
            &directory
        ) &&
        directory &&
        directory[0] != '\0') {
        snprintf(
            s_system_dir,
            sizeof(s_system_dir),
            "%s",
            directory
        );
    } else {
        snprintf(
            s_system_dir,
            sizeof(s_system_dir),
            "."
        );
    }

    s_system_dir[sizeof(s_system_dir) - 1] = '\0';

    log_msg(
        RETRO_LOG_INFO,
        "retro_init completed"
    );

    log_msg(
        RETRO_LOG_INFO,
        "System directory: %s",
        s_system_dir
    );

    direct_trace(
        "retro_init completed"
    );

    direct_trace(
        "system directory: %s",
        s_system_dir
    );
}

void retro_deinit(void)
{
    direct_trace(
        "retro_deinit entered after %llu frames",
        (unsigned long long)s_frame_number
    );

    log_msg(
        RETRO_LOG_INFO,
        "retro_deinit entered after %llu frames",
        (unsigned long long)s_frame_number
    );

    if (s_gmaster) {
        gmaster_destroy(s_gmaster);
        s_gmaster = NULL;
    }

    memset(s_frame_buffer, 0, sizeof(s_frame_buffer));
    s_frame_number = 0;
    s_last_lit_pixels = 0;
    s_previous_buttons = 0xFF;
    s_retro_run_entered = false;

    s_video_cb = NULL;
    s_audio_cb = NULL;
    s_audio_batch_cb = NULL;
    s_input_poll_cb = NULL;
    s_input_state_cb = NULL;
}

/* -------------------------------------------------------------------------
 * System information
 * ------------------------------------------------------------------------- */

unsigned retro_api_version(void)
{
    return RETRO_API_VERSION;
}

void retro_get_system_info(struct retro_system_info *info)
{
    if (!info) {
        return;
    }

    memset(info, 0, sizeof(*info));

    info->library_name =
        "Hartung Game Master (GMaster-Mini)";

    info->library_version =
        "1.0.1-bus-trace";

    info->valid_extensions =
        "bin|rom";

    info->need_fullpath =
        false;

    info->block_extract =
        false;
}

void retro_get_system_av_info(
    struct retro_system_av_info *info
)
{
    if (!info) {
        return;
    }

    memset(info, 0, sizeof(*info));

    info->geometry.base_width =
        GMASTER_SCREEN_WIDTH;

    info->geometry.base_height =
        GMASTER_SCREEN_HEIGHT;

    info->geometry.max_width =
        GMASTER_SCREEN_WIDTH;

    info->geometry.max_height =
        GMASTER_SCREEN_HEIGHT;

    info->geometry.aspect_ratio =
        (float)GMASTER_SCREEN_WIDTH /
        (float)GMASTER_SCREEN_HEIGHT;

    info->timing.fps =
        (double)GMASTER_FPS;

    info->timing.sample_rate =
        48000.0;
}

void retro_set_controller_port_device(
    unsigned port,
    unsigned device
)
{
    log_msg(
        RETRO_LOG_INFO,
        "Controller device set: port=%u device=%u",
        port,
        device
    );
}

/* -------------------------------------------------------------------------
 * Reset
 * ------------------------------------------------------------------------- */

void retro_reset(void)
{
    direct_trace(
        "retro_reset entered"
    );

    if (!s_gmaster) {
        direct_trace(
            "retro_reset failed: s_gmaster is NULL"
        );

        log_msg(
            RETRO_LOG_WARN,
            "retro_reset called without active system"
        );

        return;
    }

    log_msg(
        RETRO_LOG_INFO,
        "Manual reset requested"
    );

    gmaster_reset(s_gmaster);

    s_frame_number = 0;
    s_last_lit_pixels = 0;
    s_previous_buttons = 0xFF;

    direct_trace(
        "retro_reset completed"
    );

    log_msg(
        RETRO_LOG_INFO,
        "Manual reset completed"
    );
}

/* -------------------------------------------------------------------------
 * BIOS loading
 * ------------------------------------------------------------------------- */

static bool try_load_bios(gmaster_t *system)
{
    char path[1024];
    size_t i;

    static const char *filenames[] = {
        "d78c11agf_e19.u1",
        "gmaster.bin",
        "gmaster/d78c11agf_e19.u1"
    };

    if (!system) {
        return false;
    }

    for (i = 0;
         i < sizeof(filenames) / sizeof(filenames[0]);
         i++) {
        gmaster_err_t result;

        snprintf(
            path,
            sizeof(path),
            "%s/%s",
            s_system_dir,
            filenames[i]
        );

        path[sizeof(path) - 1] = '\0';

        log_msg(
            RETRO_LOG_INFO,
            "Trying BIOS path: %s",
            path
        );

        result = gmaster_load_bios_file(
            system,
            path
        );

        if (result == GMASTER_OK) {
            log_msg(
                RETRO_LOG_INFO,
                "Loaded official BIOS from: %s",
                path
            );

            direct_trace(
                "BIOS loaded successfully: %s",
                path
            );

            return true;
        }
    }

    direct_trace(
        "BIOS loading failed"
    );

    return false;
}

/* -------------------------------------------------------------------------
 * Content loading
 * ------------------------------------------------------------------------- */

bool retro_load_game(
    const struct retro_game_info *game
)
{
    enum retro_pixel_format pixel_format;
    const uint8_t *rom_data;
    gmaster_err_t result;
    uint32_t fingerprint;

    direct_trace(
        "retro_load_game entered"
    );

    log_msg(
        RETRO_LOG_INFO,
        "retro_load_game entered"
    );

    if (!game) {
        direct_trace(
            "retro_load_game failed: game is NULL"
        );

        return false;
    }

    log_msg(
        RETRO_LOG_INFO,
        "Content path: %s",
        game->path ? game->path : "(null)"
    );

    log_msg(
        RETRO_LOG_INFO,
        "Content data pointer: %p",
        game->data
    );

    log_msg(
        RETRO_LOG_INFO,
        "Content size: %lu bytes",
        (unsigned long)game->size
    );

    direct_trace(
        "content path: %s",
        game->path ? game->path : "(null)"
    );

    direct_trace(
        "content size: %lu",
        (unsigned long)game->size
    );

    if (!game->data || game->size == 0) {
        direct_trace(
            "retro_load_game failed: no ROM data"
        );

        log_msg(
            RETRO_LOG_ERROR,
            "No game ROM data provided"
        );

        return false;
    }

    if (game->size > GMASTER_MAX_ROM_SIZE) {
        direct_trace(
            "retro_load_game failed: ROM too large: %lu",
            (unsigned long)game->size
        );

        return false;
    }

    rom_data = (const uint8_t *)game->data;

    log_rom_preview(
        rom_data,
        game->size
    );

    fingerprint = calculate_rom_fingerprint(
        rom_data,
        game->size
    );

    log_msg(
        RETRO_LOG_INFO,
        "ROM diagnostic fingerprint: %08lX",
        (unsigned long)fingerprint
    );

    direct_trace(
        "ROM diagnostic fingerprint: %08lX",
        (unsigned long)fingerprint
    );

    pixel_format = RETRO_PIXEL_FORMAT_XRGB8888;

    if (s_environ_cb &&
        !s_environ_cb(
            RETRO_ENVIRONMENT_SET_PIXEL_FORMAT,
            &pixel_format
        )) {
        direct_trace(
            "retro_load_game failed: XRGB8888 rejected"
        );

        return false;
    }

    if (s_gmaster) {
        gmaster_destroy(s_gmaster);
        s_gmaster = NULL;
    }

    s_gmaster = gmaster_create();

    if (!s_gmaster) {
        direct_trace(
            "retro_load_game failed: gmaster_create failed"
        );

        return false;
    }

    direct_trace(
        "system created: %p",
        (void *)s_gmaster
    );

    if (!try_load_bios(s_gmaster)) {
        const char *message =
            "Missing required Game Master BIOS "
            "d78c11agf_e19.u1";

        struct retro_message frontend_message = {
            message,
            300
        };

        log_msg(
            RETRO_LOG_ERROR,
            "%s",
            message
        );

        if (s_environ_cb) {
            s_environ_cb(
                RETRO_ENVIRONMENT_SET_MESSAGE,
                &frontend_message
            );
        }

        gmaster_destroy(s_gmaster);
        s_gmaster = NULL;

        return false;
    }

    result = gmaster_load_cart_buffer(
        s_gmaster,
        rom_data,
        game->size
    );

    if (result != GMASTER_OK) {
        direct_trace(
            "cartridge loading failed: result=%d error=%s",
            (int)result,
            gmaster_get_error(s_gmaster)
        );

        log_msg(
            RETRO_LOG_ERROR,
            "Cartridge loading failed: %s",
            gmaster_get_error(s_gmaster)
        );

        gmaster_destroy(s_gmaster);
        s_gmaster = NULL;

        return false;
    }

    direct_trace(
        "cartridge loaded: size=%lu pointer=%p",
        (unsigned long)s_gmaster->cart_size,
        (void *)s_gmaster->cart_rom
    );

    log_msg(
        RETRO_LOG_INFO,
        "Cartridge loaded successfully"
    );

    gmaster_reset(s_gmaster);

    direct_trace(
        "system reset after content load"
    );

    direct_trace(
        "initial CPU state: PC=%04X SP=%04X PSW=%02X "
        "MA=%02X MB=%02X MC=%02X MCC=%02X",
        s_gmaster->cpu.pc.w.l,
        s_gmaster->cpu.sp.w.l,
        s_gmaster->cpu.psw,
        s_gmaster->cpu.ma,
        s_gmaster->cpu.mb,
        s_gmaster->cpu.mc,
        s_gmaster->cpu.mcc
    );

    s_frame_number = 0;
    s_last_lit_pixels = 0;
    s_previous_buttons = 0xFF;
    s_retro_run_entered = false;

    memset(
        s_frame_buffer,
        0,
        sizeof(s_frame_buffer)
    );

    memset(
        s_audio_mono,
        0,
        sizeof(s_audio_mono)
    );

    memset(
        s_audio_stereo,
        0,
        sizeof(s_audio_stereo)
    );

    update_variables();

    direct_trace(
        "retro_load_game completed successfully"
    );

    log_msg(
        RETRO_LOG_INFO,
        "retro_load_game completed successfully"
    );

    return true;
}

bool retro_load_game_special(
    unsigned game_type,
    const struct retro_game_info *info,
    size_t num_info
)
{
    (void)game_type;
    (void)info;
    (void)num_info;

    direct_trace(
        "retro_load_game_special called"
    );

    return false;
}

void retro_unload_game(void)
{
    direct_trace(
        "retro_unload_game entered after %llu frames",
        (unsigned long long)s_frame_number
    );

    if (s_gmaster) {
        gmaster_destroy(s_gmaster);
        s_gmaster = NULL;
    }

    memset(s_frame_buffer, 0, sizeof(s_frame_buffer));
    s_frame_number = 0;
    s_last_lit_pixels = 0;
    s_previous_buttons = 0xFF;
    s_retro_run_entered = false;
}

/* -------------------------------------------------------------------------
 * Region and memory
 * ------------------------------------------------------------------------- */

unsigned retro_get_region(void)
{
    return RETRO_REGION_NTSC;
}

void *retro_get_memory_data(unsigned id)
{
    if (!s_gmaster) {
        return NULL;
    }

    if (id == RETRO_MEMORY_SYSTEM_RAM) {
        return s_gmaster->ext_ram;
    }

    return NULL;
}

size_t retro_get_memory_size(unsigned id)
{
    if (!s_gmaster) {
        return 0;
    }

    if (id == RETRO_MEMORY_SYSTEM_RAM) {
        return sizeof(s_gmaster->ext_ram);
    }

    return 0;
}

/* -------------------------------------------------------------------------
 * Input
 * ------------------------------------------------------------------------- */

static uint8_t read_input_state(void)
{
    uint8_t buttons = 0;

    if (!s_input_state_cb) {
        return 0;
    }

#define READ_BUTTON(retro_button, gmaster_button)                     \
    do {                                                              \
        if (s_input_state_cb(                                         \
                0,                                                    \
                RETRO_DEVICE_JOYPAD,                                  \
                0,                                                    \
                retro_button                                          \
            )) {                                                      \
            buttons |= gmaster_button;                                \
        }                                                             \
    } while (0)

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_RIGHT,
        GMASTER_BTN_RIGHT
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_LEFT,
        GMASTER_BTN_LEFT
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_DOWN,
        GMASTER_BTN_DOWN
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_UP,
        GMASTER_BTN_UP
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_B,
        GMASTER_BTN_B
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_A,
        GMASTER_BTN_A
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_SELECT,
        GMASTER_BTN_SELECT
    );

    READ_BUTTON(
        RETRO_DEVICE_ID_JOYPAD_START,
        GMASTER_BTN_START
    );

#undef READ_BUTTON

    return buttons;
}

/* -------------------------------------------------------------------------
 * Frame execution
 * ------------------------------------------------------------------------- */

void retro_run(void)
{
    bool variables_updated = false;
    bool trace_this_frame;
    uint8_t buttons;
    uint32_t samples;
    uint32_t lit_pixels;
    const uint8_t *emulated_framebuffer;
    size_t i;

    if (!s_retro_run_entered) {
        s_retro_run_entered = true;

        direct_trace(
            "***** RETRO_RUN ENTERED FOR THE FIRST TIME *****"
        );

        log_msg(
            RETRO_LOG_ERROR,
            "***** RETRO_RUN ENTERED FOR THE FIRST TIME *****"
        );
    }

    if (!s_gmaster) {
        direct_trace(
            "retro_run failed: s_gmaster is NULL"
        );

        return;
    }

    trace_this_frame =
        s_frame_number < 10 ||
        (s_frame_number % 300) == 0;

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: retro_run beginning",
            (unsigned long long)s_frame_number
        );

        direct_trace(
            "frame %llu CPU before: "
            "PC=%04X PPC=%04X SP=%04X PSW=%02X "
            "A=%02X V=%02X BC=%04X DE=%04X HL=%04X "
            "MC=%02X MCC=%02X PC_OUT=%02X CHIPSEL=%02X "
            "HALT=%u TOTAL_CYCLES=%llu",
            (unsigned long long)s_frame_number,
            s_gmaster->cpu.pc.w.l,
            s_gmaster->cpu.ppc.w.l,
            s_gmaster->cpu.sp.w.l,
            s_gmaster->cpu.psw,
            s_gmaster->cpu.va.b.l,
            s_gmaster->cpu.va.b.h,
            s_gmaster->cpu.bc.w.l,
            s_gmaster->cpu.de.w.l,
            s_gmaster->cpu.hl.w.l,
            s_gmaster->cpu.mc,
            s_gmaster->cpu.mcc,
            s_gmaster->cpu.pc_out,
            s_gmaster->chipsel,
            (unsigned)s_gmaster->cpu.halt,
            (unsigned long long)s_gmaster->cpu.total_cycles
        );
		
		direct_trace(
			"frame %llu TIMER: "
			"TMM=%02X "
			"TM0=%02X "
			"TM1=%02X "
			"CNT0=%02X "
			"CNT1=%02X "
			"OVC0=%d "
			"OVC1=%d "
			"TO=%u "
			"IRR=%04X",
			(unsigned long long)s_frame_number,
			s_gmaster->cpu.tmm,
			s_gmaster->cpu.tm.b.l,
			s_gmaster->cpu.tm.b.h,
			s_gmaster->cpu.cnt.b.l,
			s_gmaster->cpu.cnt.b.h,
			s_gmaster->cpu.ovc0,
			s_gmaster->cpu.ovc1,
			s_gmaster->cpu.to,
			(unsigned)s_gmaster->cpu.irr
		);

		direct_trace(
			"frame %llu TIMER EVENTS: "
			"tm0_matches=%llu "
			"tm1_matches=%llu "
			"to_toggles=%llu",
			(unsigned long long)s_frame_number,
			(unsigned long long)s_gmaster->cpu.debug_timer0_matches,
			(unsigned long long)s_gmaster->cpu.debug_timer1_matches,
			(unsigned long long)s_gmaster->cpu.debug_to_toggles
		);
    }

    if (s_environ_cb &&
        s_environ_cb(
            RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE,
            &variables_updated
        ) &&
        variables_updated) {
        update_variables();
    }

    if (s_input_poll_cb) {
        s_input_poll_cb();
    }

    buttons = read_input_state();

    if (buttons != s_previous_buttons) {
        direct_trace(
            "frame %llu: input changed to 0x%02X",
            (unsigned long long)s_frame_number,
            buttons
        );

        s_previous_buttons = buttons;
    }

    gmaster_set_inputs(
        s_gmaster,
        buttons
    );

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: before gmaster_run_frame",
            (unsigned long long)s_frame_number
        );
    }

    gmaster_run_frame(
        s_gmaster
    );

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: after gmaster_run_frame",
            (unsigned long long)s_frame_number
        );

        direct_trace(
            "frame %llu CPU after: "
            "PC=%04X PPC=%04X SP=%04X PSW=%02X "
            "A=%02X V=%02X BC=%04X DE=%04X HL=%04X "
            "MC=%02X MCC=%02X PC_OUT=%02X CHIPSEL=%02X "
            "HALT=%u TOTAL_CYCLES=%llu FRAME_CYCLES=%lu",
            (unsigned long long)s_frame_number,
            s_gmaster->cpu.pc.w.l,
            s_gmaster->cpu.ppc.w.l,
            s_gmaster->cpu.sp.w.l,
            s_gmaster->cpu.psw,
            s_gmaster->cpu.va.b.l,
            s_gmaster->cpu.va.b.h,
            s_gmaster->cpu.bc.w.l,
            s_gmaster->cpu.de.w.l,
            s_gmaster->cpu.hl.w.l,
            s_gmaster->cpu.mc,
            s_gmaster->cpu.mcc,
            s_gmaster->cpu.pc_out,
            s_gmaster->chipsel,
            (unsigned)s_gmaster->cpu.halt,
            (unsigned long long)s_gmaster->cpu.total_cycles,
            (unsigned long)s_gmaster->frame_cycles
        );

        direct_trace(
            "frame %llu BUS totals: "
            "reads=%llu writes=%llu cart_reads=%llu ram_writes=%llu "
            "port_writes=%llu portc_writes=%llu "
            "lcd0_writes=%llu lcd1_writes=%llu",
            (unsigned long long)s_frame_number,
            (unsigned long long)s_gmaster->debug_bus_reads,
            (unsigned long long)s_gmaster->debug_bus_writes,
            (unsigned long long)s_gmaster->debug_cart_reads,
            (unsigned long long)s_gmaster->debug_ram_writes,
            (unsigned long long)s_gmaster->debug_port_writes,
            (unsigned long long)s_gmaster->debug_portc_writes,
            (unsigned long long)s_gmaster->debug_lcd0_writes,
            (unsigned long long)s_gmaster->debug_lcd1_writes
        );

        direct_trace(
            "frame %llu BUS last: "
            "read_addr=%04X write_addr=%04X "
            "port=%02X port_data=%02X chipsel=%02X",
            (unsigned long long)s_frame_number,
            s_gmaster->debug_last_read_addr,
            s_gmaster->debug_last_write_addr,
            s_gmaster->debug_last_port,
            s_gmaster->debug_last_port_data,
            s_gmaster->chipsel
        );
    }

    emulated_framebuffer =
        gmaster_get_framebuffer(s_gmaster);

    lit_pixels = 0;

    if (emulated_framebuffer) {
        for (i = 0;
             i < GMASTER_SCREEN_WIDTH *
                 GMASTER_SCREEN_HEIGHT;
             i++) {
            if (emulated_framebuffer[i] != 0) {
                lit_pixels++;
            }
        }
    } else {
        direct_trace(
            "frame %llu: framebuffer pointer is NULL",
            (unsigned long long)s_frame_number
        );
    }

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: lit_pixels=%lu previous=%lu",
            (unsigned long long)s_frame_number,
            (unsigned long)lit_pixels,
            (unsigned long)s_last_lit_pixels
        );
    }

    s_last_lit_pixels = lit_pixels;

    gmaster_render_rgb32(
        s_gmaster,
        s_frame_buffer,
        GMASTER_PADDED_WIDTH * sizeof(uint32_t),
        s_palette
    );

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: after RGB rendering",
            (unsigned long long)s_frame_number
        );
    }

    if (s_video_cb) {
        s_video_cb(
            s_frame_buffer,
            GMASTER_SCREEN_WIDTH,
            GMASTER_SCREEN_HEIGHT,
            GMASTER_PADDED_WIDTH * sizeof(uint32_t)
        );
    }

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: after video callback",
            (unsigned long long)s_frame_number
        );
    }

    samples = gmaster_read_audio(
        s_gmaster,
        s_audio_mono,
        sizeof(s_audio_mono) /
            sizeof(s_audio_mono[0])
    );

    if (samples >
        sizeof(s_audio_mono) /
            sizeof(s_audio_mono[0])) {
        direct_trace(
            "frame %llu: audio sample count clamped from %lu",
            (unsigned long long)s_frame_number,
            (unsigned long)samples
        );

        samples =
            sizeof(s_audio_mono) /
            sizeof(s_audio_mono[0]);
    }

    if (samples > 0) {
        for (i = 0; i < samples; i++) {
            s_audio_stereo[i * 2] =
                s_audio_mono[i];

            s_audio_stereo[i * 2 + 1] =
                s_audio_mono[i];
        }

        if (s_audio_batch_cb) {
            s_audio_batch_cb(
                s_audio_stereo,
                samples
            );
        } else if (s_audio_cb) {
            for (i = 0; i < samples; i++) {
                s_audio_cb(
                    s_audio_stereo[i * 2],
                    s_audio_stereo[i * 2 + 1]
                );
            }
        }
    }

    if (trace_this_frame) {
        direct_trace(
            "frame %llu: completed with %lu audio samples",
            (unsigned long long)s_frame_number,
            (unsigned long)samples
        );
    }

    s_frame_number++;
}

/* -------------------------------------------------------------------------
 * Save states
 * ------------------------------------------------------------------------- */

size_t retro_serialize_size(void)
{
    size_t size;

    size = gmaster_state_size();

    direct_trace(
        "retro_serialize_size returned %lu",
        (unsigned long)size
    );

    return size;
}

bool retro_serialize(
    void *data,
    size_t size
)
{
    size_t required_size;

    direct_trace(
        "retro_serialize TEST entered: "
        "data=%p size=%lu",
        data,
        (unsigned long)size
    );

    required_size =
        gmaster_state_size();

    direct_trace(
        "retro_serialize TEST required_size=%lu",
        (unsigned long)required_size
    );

    if (!data) {
        direct_trace(
            "retro_serialize TEST failed: data is NULL"
        );

        return false;
    }

    if (size < required_size) {
        direct_trace(
            "retro_serialize TEST failed: "
            "size=%lu required=%lu",
            (unsigned long)size,
            (unsigned long)required_size
        );

        return false;
    }

    if (!s_gmaster) {
        return false;
    }

    return gmaster_save_state(
        s_gmaster,
        data,
        size
    );
}

bool retro_unserialize(
    const void *data,
    size_t size
)
{
    bool result;

    direct_trace(
        "retro_unserialize entered: size=%lu",
        (unsigned long)size
    );

    if (!s_gmaster || !data || size == 0) {
        direct_trace(
            "retro_unserialize rejected arguments"
        );

        return false;
    }

    result = gmaster_load_state(
        s_gmaster,
        data,
        size
    );

    direct_trace(
        "retro_unserialize completed: result=%d",
        result ? 1 : 0
    );

    return result;
}

/* -------------------------------------------------------------------------
 * Cheats
 * ------------------------------------------------------------------------- */

void retro_cheat_reset(void)
{
}

void retro_cheat_set(
    unsigned index,
    bool enabled,
    const char *code
)
{
    (void)index;
    (void)enabled;
    (void)code;
}