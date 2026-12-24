/**
 * @file scaler.h
 * @brief High-performance 7x integer scaler & bezel compositor for 640x480.
 */

#ifndef SCALER_H
#define SCALER_H

#include <stdint.h>
#include <stddef.h>
#include "gmaster.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MIYOO_SCREEN_WIDTH   640
#define MIYOO_SCREEN_HEIGHT  480

/* 7x integer scale dimensions */
#define GMASTER_SCALE_FACTOR 7
#define GMASTER_SCALED_WIDTH  (GMASTER_SCREEN_WIDTH * GMASTER_SCALE_FACTOR)   /* 427 */
#define GMASTER_SCALED_HEIGHT (GMASTER_SCREEN_HEIGHT * GMASTER_SCALE_FACTOR)  /* 448 */

#define GMASTER_OFFSET_X     ((MIYOO_SCREEN_WIDTH - GMASTER_SCALED_WIDTH) / 2)   /* 106 */
#define GMASTER_OFFSET_Y     ((MIYOO_SCREEN_HEIGHT - GMASTER_SCALED_HEIGHT) / 2) /* 16 */

/* Clear screen or draw dark Game Master styled bezel frame */
void scaler_init_framebuffer(uint32_t *fb640x480);

/* Perform 7x integer scale with selected palette */
void scaler_render_7x(const uint8_t *src_1bpp, uint32_t *fb640x480, gmaster_palette_t pal);

/* Draw simple 8x8 bitmap text onto 640x480 framebuffer */
void scaler_draw_text(uint32_t *fb640x480, int x, int y, const char *str, uint32_t fg_color, uint32_t bg_color);

#ifdef __cplusplus
}
#endif

#endif /* SCALER_H */
