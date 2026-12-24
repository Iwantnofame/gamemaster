/**
 * @file menu.h
 * @brief Lightweight in-game OSD pause menu for Miyoo Mini Plus.
 */

#ifndef MENU_H
#define MENU_H

#include <stdint.h>
#include <stdbool.h>
#include "gmaster.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MENU_ACTION_NONE = 0,
    MENU_ACTION_RESUME,
    MENU_ACTION_SAVE_STATE,
    MENU_ACTION_LOAD_STATE,
    MENU_ACTION_RESET,
    MENU_ACTION_EXIT
} menu_action_t;

typedef struct {
    bool active;
    int  selected_item;
    int  current_slot;
    gmaster_palette_t *palette_ptr;
    char message[64];
    int  message_timer;
} menu_t;

void menu_init(menu_t *m, gmaster_palette_t *pal);
void menu_toggle(menu_t *m);

/* Handle menu inputs. Returns action triggered by user. */
menu_action_t menu_update(menu_t *m, uint8_t just_pressed);

/* Render menu overlay onto 640x480 framebuffer */
void menu_draw(const menu_t *m, uint32_t *fb640x480);

/* Set temporary status message (e.g. "State Saved to Slot 1") */
void menu_set_message(menu_t *m, const char *msg);

#ifdef __cplusplus
}
#endif

#endif /* MENU_H */
