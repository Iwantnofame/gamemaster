/**
 * @file main_standalone.c
 * @brief Standalone SDL application for the Miyoo Mini Plus (OnionOS / Spruce / Stock).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <SDL/SDL.h>

#include "gmaster.h"
#include "scaler.h"
#include "menu.h"

/* Miyoo Mini key bindings */
#define MIYOO_KEY_UP       SDLK_UP
#define MIYOO_KEY_DOWN     SDLK_DOWN
#define MIYOO_KEY_LEFT     SDLK_LEFT
#define MIYOO_KEY_RIGHT    SDLK_RIGHT
#define MIYOO_KEY_A        SDLK_LCTRL
#define MIYOO_KEY_B        SDLK_LALT
#define MIYOO_KEY_X        SDLK_SPACE
#define MIYOO_KEY_Y        SDLK_LSHIFT
#define MIYOO_KEY_L1       SDLK_e
#define MIYOO_KEY_R1       SDLK_t
#define MIYOO_KEY_L2       SDLK_TAB
#define MIYOO_KEY_R2       SDLK_BACKSPACE
#define MIYOO_KEY_SELECT   SDLK_RCTRL
#define MIYOO_KEY_START    SDLK_RETURN
#define MIYOO_KEY_MENU     SDLK_ESCAPE

static gmaster_t *s_gmaster = NULL;
static SDL_Surface *s_screen = NULL;
static gmaster_palette_t s_palette = GMASTER_PALETTE_ORIGINAL;
static menu_t s_menu;
static char s_rom_path[512] = {0};

/* SDL Audio callback */
static void sdl_audio_callback(void *userdata, Uint8 *stream, int len)
{
    gmaster_t *sys = (gmaster_t *)userdata;
    int16_t *dest = (int16_t *)stream;
    uint32_t samples_needed = len / sizeof(int16_t);

    uint32_t got = gmaster_read_audio(sys, dest, samples_needed);
    if (got < samples_needed) {
        memset(&dest[got], 0, (samples_needed - got) * sizeof(int16_t));
    }
}

static void get_state_path(const char *rom, int slot, char *out, size_t max)
{
    snprintf(out, max, "%s.st%d", rom, slot);
}

static bool save_state_file(gmaster_t *sys, const char *rom, int slot)
{
    char path[512];
    get_state_path(rom, slot, path, sizeof(path));
    size_t sz = gmaster_state_size();
    void *buf = malloc(sz);
    if (!buf) return false;

    bool ok = false;
    if (gmaster_save_state(sys, buf, sz)) {
        FILE *fp = fopen(path, "wb");
        if (fp) {
            if (fwrite(buf, 1, sz, fp) == sz) {
                ok = true;
            }
            fclose(fp);
        }
    }
    free(buf);
    return ok;
}

static bool load_state_file(gmaster_t *sys, const char *rom, int slot)
{
    char path[512];
    get_state_path(rom, slot, path, sizeof(path));
    FILE *fp = fopen(path, "rb");
    if (!fp) return false;

    size_t sz = gmaster_state_size();
    void *buf = malloc(sz);
    if (!buf) {
        fclose(fp);
        return false;
    }

    bool ok = false;
    if (fread(buf, 1, sz, fp) == sz) {
        ok = gmaster_load_state(sys, buf, sz);
    }
    fclose(fp);
    free(buf);
    return ok;
}

/* Locate authentic BIOS according to Option B */
static bool find_and_load_bios(gmaster_t *sys)
{
    const char *candidates[] = {
        "bios/d78c11agf_e19.u1",
        "./bios/d78c11agf_e19.u1",
        "../bios/d78c11agf_e19.u1",
        "d78c11agf_e19.u1",
        "/mnt/SDCARD/Bios/d78c11agf_e19.u1",
        "/mnt/SDCARD/Emu/GMASTER/bios/d78c11agf_e19.u1",
        "bios/gmaster.bin",
        "gmaster.bin"
    };

    for (size_t i = 0; i < sizeof(candidates)/sizeof(candidates[0]); i++) {
        if (gmaster_load_bios_file(sys, candidates[i]) == GMASTER_OK) {
            printf("[GMaster] Loaded BIOS from: %s\n", candidates[i]);
            return true;
        }
    }
    return false;
}

static void show_error_screen(const char *msg)
{
    uint32_t *fb = (uint32_t *)s_screen->pixels;
    for (int i = 0; i < MIYOO_SCREEN_WIDTH * MIYOO_SCREEN_HEIGHT; i++) {
        fb[i] = 0xFF141720;
    }

    scaler_draw_text(fb, 190, 80,  "=== REQUIRED BIOS MISSING ===", 0xFFF05050, 0);
    scaler_draw_text(fb, 60,  130, "The official Hartung Game Master BIOS is required.", 0xFFE0E0E0, 0);
    scaler_draw_text(fb, 60,  150, "File needed:  d78c11agf_e19.u1  (4096 bytes)", 0xFFF0C040, 0);
    scaler_draw_text(fb, 60,  190, "Please copy d78c11agf_e19.u1 into one of these paths:", 0xFFB0B0B0, 0);
    scaler_draw_text(fb, 80,  215, "1. SDCARD/Emu/GMASTER/bios/d78c11agf_e19.u1", 0xFF90D0FF, 0);
    scaler_draw_text(fb, 80,  235, "2. SDCARD/Bios/d78c11agf_e19.u1", 0xFF90D0FF, 0);
    scaler_draw_text(fb, 80,  255, "3. Same folder as gmaster_mini executable", 0xFF90D0FF, 0);

    scaler_draw_text(fb, 180, 360, "Press any button to return to OnionOS", 0xFF808898, 0);

    SDL_Flip(s_screen);

    /* Wait for key press */
    bool wait = true;
    while (wait) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_KEYDOWN || ev.type == SDL_QUIT) {
                wait = false;
                break;
            }
        }
        SDL_Delay(20);
    }
}

int main(int argc, char *argv[])
{
    printf("Starting Hartung Game Master Emulator for Miyoo Mini Plus...\n");

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <path_to_game.bin>\n", argv[0]);
        return 1;
    }
    snprintf(s_rom_path, sizeof(s_rom_path), "%s", argv[1]);

    /* Initialize SDL */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) < 0) {
        fprintf(stderr, "Failed to initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    s_screen = SDL_SetVideoMode(MIYOO_SCREEN_WIDTH, MIYOO_SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (!s_screen) {
        fprintf(stderr, "Failed to set video mode 640x480: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_ShowCursor(SDL_DISABLE);

    /* Create emulator instance */
    s_gmaster = gmaster_create();
    if (!s_gmaster) {
        fprintf(stderr, "Failed to create Game Master emulator instance.\n");
        SDL_Quit();
        return 1;
    }

    /* Option B: Enforce official BIOS requirement */
    if (!find_and_load_bios(s_gmaster)) {
        show_error_screen("Missing official BIOS");
        gmaster_destroy(s_gmaster);
        SDL_Quit();
        return 1;
    }

    /* Load game cartridge */
    if (gmaster_load_cart_file(s_gmaster, s_rom_path) != GMASTER_OK) {
        fprintf(stderr, "Failed to load ROM: %s\n", gmaster_get_error(s_gmaster));
        gmaster_destroy(s_gmaster);
        SDL_Quit();
        return 1;
    }

    /* Setup Audio */
    SDL_AudioSpec desired, obtained;
    memset(&desired, 0, sizeof(desired));
    desired.freq     = 48000;
    desired.format   = AUDIO_S16SYS;
    desired.channels = 1;
    desired.samples  = 1024;
    desired.callback = sdl_audio_callback;
    desired.userdata = s_gmaster;

    if (SDL_OpenAudio(&desired, &obtained) >= 0) {
        SDL_PauseAudio(0);
    } else {
        fprintf(stderr, "Audio init warning: %s\n", SDL_GetError());
    }

    menu_init(&s_menu, &s_palette);

    /* Clear framebuffer and draw bezel */
    scaler_init_framebuffer((uint32_t *)s_screen->pixels);
    SDL_Flip(s_screen);

    /* Main Execution Loop */
    bool running = true;
    uint8_t input_mask = 0;
    uint8_t prev_input_mask = 0;
    const uint32_t frame_duration_ms = 1000 / GMASTER_FPS; /* 16.66 ms */

    while (running) {
        uint32_t frame_start = SDL_GetTicks();

        /* Poll SDL events */
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                running = false;
                break;
            }
            if (ev.type == SDL_KEYDOWN) {
                switch (ev.key.keysym.sym) {
                case MIYOO_KEY_UP:     input_mask |= GMASTER_BTN_UP; break;
                case MIYOO_KEY_DOWN:   input_mask |= GMASTER_BTN_DOWN; break;
                case MIYOO_KEY_LEFT:   input_mask |= GMASTER_BTN_LEFT; break;
                case MIYOO_KEY_RIGHT:  input_mask |= GMASTER_BTN_RIGHT; break;
                case MIYOO_KEY_A:      input_mask |= GMASTER_BTN_A; break;
                case MIYOO_KEY_B:      input_mask |= GMASTER_BTN_B; break;
                case MIYOO_KEY_SELECT: input_mask |= GMASTER_BTN_SELECT; break;
                case MIYOO_KEY_START:  input_mask |= GMASTER_BTN_START; break;
                case MIYOO_KEY_MENU:
                    menu_toggle(&s_menu);
                    break;
                case MIYOO_KEY_L1: /* Quick save */
                    if (save_state_file(s_gmaster, s_rom_path, s_menu.current_slot)) {
                        menu_set_message(&s_menu, "Quick State Saved!");
                    }
                    break;
                case MIYOO_KEY_R1: /* Quick load */
                    if (load_state_file(s_gmaster, s_rom_path, s_menu.current_slot)) {
                        menu_set_message(&s_menu, "Quick State Loaded!");
                    }
                    break;
                case MIYOO_KEY_L2:
                case MIYOO_KEY_R2: /* Cycle palette */
                    s_palette = (gmaster_palette_t)((s_palette + 1) % GMASTER_PALETTE_COUNT);
                    break;
                default: break;
                }
            } else if (ev.type == SDL_KEYUP) {
                switch (ev.key.keysym.sym) {
                case MIYOO_KEY_UP:     input_mask &= ~GMASTER_BTN_UP; break;
                case MIYOO_KEY_DOWN:   input_mask &= ~GMASTER_BTN_DOWN; break;
                case MIYOO_KEY_LEFT:   input_mask &= ~GMASTER_BTN_LEFT; break;
                case MIYOO_KEY_RIGHT:  input_mask &= ~GMASTER_BTN_RIGHT; break;
                case MIYOO_KEY_A:      input_mask &= ~GMASTER_BTN_A; break;
                case MIYOO_KEY_B:      input_mask &= ~GMASTER_BTN_B; break;
                case MIYOO_KEY_SELECT: input_mask &= ~GMASTER_BTN_SELECT; break;
                case MIYOO_KEY_START:  input_mask &= ~GMASTER_BTN_START; break;
                default: break;
                }
            }
        }

        uint8_t just_pressed = input_mask & ~prev_input_mask;
        prev_input_mask = input_mask;

        if (s_menu.active) {
            /* Process menu */
            menu_action_t action = menu_update(&s_menu, just_pressed);
            if (action == MENU_ACTION_EXIT) {
                running = false;
            } else if (action == MENU_ACTION_RESET) {
                gmaster_reset(s_gmaster);
                menu_set_message(&s_menu, "Console Reset");
            } else if (action == MENU_ACTION_SAVE_STATE) {
                if (save_state_file(s_gmaster, s_rom_path, s_menu.current_slot)) {
                    menu_set_message(&s_menu, "State Saved Successfully!");
                } else {
                    menu_set_message(&s_menu, "Error Saving State");
                }
            } else if (action == MENU_ACTION_LOAD_STATE) {
                if (load_state_file(s_gmaster, s_rom_path, s_menu.current_slot)) {
                    menu_set_message(&s_menu, "State Loaded Successfully!");
                } else {
                    menu_set_message(&s_menu, "No State in Slot");
                }
            }
        } else {
            /* Run game frame */
            gmaster_set_inputs(s_gmaster, input_mask);
            gmaster_run_frame(s_gmaster);
        }

        /* 7x integer scale rendering to 640x480 */
        SDL_LockSurface(s_screen);
        uint32_t *fb = (uint32_t *)s_screen->pixels;
        scaler_render_7x(gmaster_get_framebuffer(s_gmaster), fb, s_palette);

        /* Draw menu or toast notifications */
        menu_draw(&s_menu, fb);
        SDL_UnlockSurface(s_screen);

        SDL_Flip(s_screen);

        /* Frame Rate Governor (60 Hz) */
        uint32_t elapsed = SDL_GetTicks() - frame_start;
        if (elapsed < frame_duration_ms) {
            SDL_Delay(frame_duration_ms - elapsed);
        }
    }

    /* Cleanup */
    SDL_CloseAudio();
    gmaster_destroy(s_gmaster);
    SDL_Quit();

    printf("Exiting Hartung Game Master cleanly.\n");
    return 0;
}
