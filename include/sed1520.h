/**
 * @file sed1520.h
 * @brief Standalone Epson SED1520 LCD Driver emulator.
 *
 * Emulates the SED1520 LCD controller chips used in the Hartung Game Master.
 * Two SED1520 controllers operate in tandem to drive the 61x64 1-bit screen.
 */

#ifndef SED1520_H
#define SED1520_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SED1520_DDR_SIZE    320 /* 80 columns x 4 pages */
#define SED1520_PAGE_SIZE   80

typedef struct {
    uint8_t ddr[SED1520_DDR_SIZE]; /* Display Data RAM */
    uint8_t lcd_on;                /* Display ON/OFF (1 = ON, 0 = OFF) */
    uint8_t busy;                  /* Busy flag */
    uint8_t page;                  /* Current page (0..3) */
    uint8_t column;                /* Current column pointer (0..79) */
    uint8_t old_column;            /* Saved column for read-modify-write */
    uint8_t start_line;            /* Display start line (0..31) */
    uint8_t adc;                   /* ADC select (0 = normal, 1 = reverse) */
    uint8_t modify_write;          /* Read-modify-write mode flag */
    uint8_t data;                  /* Internal read/write latch */
    uint8_t duty;                  /* Duty select (1/16 or 1/32) */
    uint8_t static_drive;          /* Static drive ON/OFF */
} sed1520_t;

/* Reset SED1520 state to power-on defaults */
void sed1520_init(sed1520_t *lcd);
void sed1520_reset(sed1520_t *lcd);

/* Read / Write register or data (offset 0 = control/status, offset 1 = data) */
void    sed1520_write(sed1520_t *lcd, uint8_t offset, uint8_t data);
uint8_t sed1520_read(sed1520_t *lcd, uint8_t offset);

/* Render this controller's 32 scanlines into a 61x64 1-byte-per-pixel buffer */
void sed1520_render(const sed1520_t *lcd, uint8_t *fb, int y_offset);

#ifdef __cplusplus
}
#endif

#endif /* SED1520_H */
