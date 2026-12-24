/**
 * @file menu.c
 * @brief In-game pause menu implementation for Miyoo Mini Plus.
 */

#include "menu.h"
#include "scaler.h"
#include <stdio.h>
#include <string.h>

enum {
    ITEM_RESUME = 0,
    ITEM_SAVE_STATE,
    ITEM_LOAD_STATE,
    ITEM_PALETTE,
    ITEM_RESET,
    ITEM_EXIT,
    ITEM_COUNT
};

static const char *s_palette_names[] = {
    "Original (Pea Green)",
    "Pocket B&W",
    "Amber Glow",
    "Cyber Cyan"
};

void menu_init(menu_t *m, gmaster_palette_t *pal)
{
    m->active        = false;
    m->selected_item = ITEM_RESUME;
    m->current_slot  = 0;
    m->palette_ptr   = pal;
    m->message[0]    = '\0';
    m->message_timer = 0;
}

void menu_toggle(menu_t *m)
{
    m->active = !m->active;
    if (m->active) {
        m->selected_item = ITEM_RESUME;
    }
}

void menu_set_message(menu_t *m, const char *msg)
{
    snprintf(m->message, sizeof(m->message), "%s", msg);
    m->message_timer = 120; /* 2 seconds at 60 FPS */
}

menu_action_t menu_update(menu_t *m, uint8_t just_pressed)
{
    if (m->message_timer > 0) {
        m->message_timer--;
    }

    if (!m->active) {
        return MENU_ACTION_NONE;
    }

    /* Navigate items */
    if (just_pressed & GMASTER_BTN_UP) {
        m->selected_item = (m->selected_item + ITEM_COUNT - 1) % ITEM_COUNT;
    }
    if (just_pressed & GMASTER_BTN_DOWN) {
        m->selected_item = (m->selected_item + 1) % ITEM_COUNT;
    }

    /* Change slot or palette */
    if (just_pressed & GMASTER_BTN_LEFT) {
        if (m->selected_item == ITEM_SAVE_STATE || m->selected_item == ITEM_LOAD_STATE) {
            m->current_slot = (m->current_slot + 9) % 10;
        } else if (m->selected_item == ITEM_PALETTE && m->palette_ptr) {
            *m->palette_ptr = (gmaster_palette_t)((*m->palette_ptr + GMASTER_PALETTE_COUNT - 1) % GMASTER_PALETTE_COUNT);
        }
    }
    if (just_pressed & GMASTER_BTN_RIGHT) {
        if (m->selected_item == ITEM_SAVE_STATE || m->selected_item == ITEM_LOAD_STATE) {
            m->current_slot = (m->current_slot + 1) % 10;
        } else if (m->selected_item == ITEM_PALETTE && m->palette_ptr) {
            *m->palette_ptr = (gmaster_palette_t)((*m->palette_ptr + 1) % GMASTER_PALETTE_COUNT);
        }
    }

    /* Confirm / Select (Button A) */
    if (just_pressed & GMASTER_BTN_A) {
        switch (m->selected_item) {
        case ITEM_RESUME:
            m->active = false;
            return MENU_ACTION_RESUME;
        case ITEM_SAVE_STATE:
            return MENU_ACTION_SAVE_STATE;
        case ITEM_LOAD_STATE:
            return MENU_ACTION_LOAD_STATE;
        case ITEM_RESET:
            m->active = false;
            return MENU_ACTION_RESET;
        case ITEM_EXIT:
            return MENU_ACTION_EXIT;
        default:
            break;
        }
    }

    /* Cancel (Button B) */
    if (just_pressed & GMASTER_BTN_B) {
        m->active = false;
        return MENU_ACTION_RESUME;
    }

    return MENU_ACTION_NONE;
}

void menu_draw(const menu_t *m, uint32_t *fb)
{
    if (!m->active && m->message_timer <= 0) {
        return;
    }

    /* If only toast message is active without full menu */
    if (!m->active && m->message_timer > 0) {
        /* Draw message pill at bottom center */
        int mx = 180, my = 430, mw = 280, mh = 26;
        for (int y = my; y < my + mh; y++) {
            for (int x = mx; x < mx + mw; x++) {
                fb[y * MIYOO_SCREEN_WIDTH + x] = 0xFF10141C;
            }
        }
        scaler_draw_text(fb, mx + 16, my + 9, m->message, 0xFF4AE290, 0);
        return;
    }

    /* Full pause menu dialog */
    int box_x = 160;
    int box_y = 110;
    int box_w = 320;
    int box_h = 240;

    /* Dark semi-opaque backdrop */
    for (int y = box_y; y < box_y + box_h; y++) {
        for (int x = box_x; x < box_x + box_w; x++) {
            if (x == box_x || x == box_x + box_w - 1 || y == box_y || y == box_y + box_h - 1) {
                fb[y * MIYOO_SCREEN_WIDTH + x] = 0xFF5A6678; /* Border */
            } else {
                fb[y * MIYOO_SCREEN_WIDTH + x] = 0xFF14171E; /* Background */
            }
        }
    }

    /* Header */
    scaler_draw_text(fb, box_x + 104, box_y + 16, "PAUSE MENU", 0xFFE0E6F0, 0);

    /* Menu items */
    char buf[64];
    int item_y = box_y + 50;
    const int step_y = 24;

    for (int i = 0; i < ITEM_COUNT; i++) {
        uint32_t fg = (i == m->selected_item) ? 0xFF58E080 : 0xFFB0B8C8;
        const char *cursor = (i == m->selected_item) ? "> " : "  ";

        switch (i) {
        case ITEM_RESUME:
            snprintf(buf, sizeof(buf), "%sResume", cursor);
            break;
        case ITEM_SAVE_STATE:
            snprintf(buf, sizeof(buf), "%sSave State  [Slot %d]", cursor, m->current_slot);
            break;
        case ITEM_LOAD_STATE:
            snprintf(buf, sizeof(buf), "%sLoad State  [Slot %d]", cursor, m->current_slot);
            break;
        case ITEM_PALETTE: {
            int p_idx = m->palette_ptr ? (int)(*m->palette_ptr) : 0;
            snprintf(buf, sizeof(buf), "%sPalette: <%s>", cursor, s_palette_names[p_idx]);
            break;
        }
        case ITEM_RESET:
            snprintf(buf, sizeof(buf), "%sReset Game", cursor);
            break;
        case ITEM_EXIT:
            snprintf(buf, sizeof(buf), "%sExit to OnionOS", cursor);
            break;
        }

        scaler_draw_text(fb, box_x + 24, item_y, buf, fg, 0);
        item_y += step_y;
    }

    /* Status toast message if any */
    if (m->message_timer > 0) {
        scaler_draw_text(fb, box_x + 30, box_y + 195, m->message, 0xFFF0B030, 0);
    }

    /* Footer hints */
    scaler_draw_text(fb, box_x + 40, box_y + 215, "(A) Select   (B) Back", 0xFF707888, 0);
}
