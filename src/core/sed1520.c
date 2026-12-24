/**
 * @file sed1520.c
 * @brief Standalone Epson SED1520 LCD controller implementation.
 */

#include "sed1520.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* -------------------------------------------------------------------------
 * Internal helpers
 * ------------------------------------------------------------------------- */

static uint32_t sed1520_ddr_address(
    const sed1520_t *lcd
)
{
    uint32_t page;
    uint32_t column;

    page =
        (uint32_t)(lcd->page & 0x03);

    column =
        (uint32_t)lcd->column;

    return (
        page * SED1520_PAGE_SIZE +
        column
    ) % SED1520_DDR_SIZE;
}

static void sed1520_increment_column(
    sed1520_t *lcd
)
{
    /*
     * The SED1520 has an 80-column display RAM row. Keep the column in the
     * valid 0-79 range so sequential transfers wrap cleanly.
     */
    lcd->column++;

    if (lcd->column >= SED1520_PAGE_SIZE) {
        lcd->column = 0;
    }
}

/* -------------------------------------------------------------------------
 * Initialization and reset
 * ------------------------------------------------------------------------- */

void sed1520_init(
    sed1520_t *lcd
)
{
    if (!lcd) {
        return;
    }

    sed1520_reset(lcd);
}

void sed1520_reset(
    sed1520_t *lcd
)
{
    if (!lcd) {
        return;
    }

    memset(
        lcd->ddr,
        0,
        sizeof(lcd->ddr)
    );

    lcd->lcd_on = 0;
    lcd->busy = 0;

    /*
     * SED1520 reset defaults (matching MAME sed1520.cpp device_reset).
     */
    lcd->page = 3;
    lcd->column = 0;
    lcd->old_column = 0;
    lcd->start_line = 0;

    lcd->adc = 1;
    lcd->modify_write = 0;
    lcd->data = 0;
    lcd->duty = 0;
    lcd->static_drive = 0;
}

/* -------------------------------------------------------------------------
 * Register writes
 * ------------------------------------------------------------------------- */

void sed1520_write(
    sed1520_t *lcd,
    uint8_t offset,
    uint8_t data
)
{
    if (!lcd) {
        return;
    }

    /*
     * A0/register-select behavior:
     *
     * offset bit 0 = 0: command/status register
     * offset bit 0 = 1: display data register
     */
    if (offset & 0x01) {
		uint32_t address;

		lcd->data = data;

		/*
		 * The column register can contain values beyond the 80-column DDR
		 * range. Hardware does not wrap an invalid column back to zero.
		 * Writes are ignored until software supplies another valid column.
		 */
		if (lcd->column < SED1520_PAGE_SIZE) {
			address =
				sed1520_ddr_address(lcd);

			lcd->ddr[address] =
				data;

			lcd->column++;
		}

		return;
	}

    /*
     * Display ON/OFF:
     *
     * 0xAE = display OFF
     * 0xAF = display ON
     *
     * The previous implementation switched on data & 0xFC and compared
     * against 0xAE. That comparison could never succeed because:
     *
     * 0xAE & 0xFC = 0xAC
     * 0xAF & 0xFC = 0xAC
     *
     * As a result, lcd_on remained zero permanently and every rendered
     * frame was cleared.
     */
    if ((data & 0xFE) == 0xAE) {
        lcd->lcd_on =
            (uint8_t)(data & 0x01);

        return;
    }

    /*
     * Display start line:
     *
     * 0xC0-0xDF select display RAM line 0-31.
     */
    if ((data & 0xE0) == 0xC0) {
        lcd->start_line =
            (uint8_t)(data & 0x1F);

        return;
    }

    /*
     * Page address:
     *
     * 0xB8-0xBB select pages 0-3.
     */
    if ((data & 0xFC) == 0xB8) {
        lcd->page =
            (uint8_t)(data & 0x03);

        return;
    }

    /*
     * Column address:
     *
     * 0x00-0x4F select columns 0-79.
     */
	if ((data & 0x80) == 0x00) {
		lcd->column =
			(uint8_t)(data & 0x7F);

		return;
	}

    switch (data) {
        case 0xA0:
            /*
             * ADC normal.
             */
            lcd->adc = 0;
            break;

        case 0xA1:
            /*
             * ADC reverse.
             */
            lcd->adc = 1;
            break;

        case 0xA4:
            /*
             * Normal display from display RAM.
             */
            lcd->static_drive = 0;
            break;

        case 0xA5:
            /*
             * Static-drive/all-pixels display.
             */
            lcd->static_drive = 1;
            break;

        case 0xA8:
            /*
             * 1/16 duty.
             */
            lcd->duty = 0;
            break;

        case 0xA9:
            /*
             * 1/32 duty.
             */
            lcd->duty = 1;
            break;

        case 0xE0:
            /*
             * Begin read-modify-write operation.
             */
            lcd->modify_write = 1;
            lcd->old_column = lcd->column;
            break;

        case 0xEE:
            /*
             * End read-modify-write operation.
             */
            lcd->modify_write = 0;
            lcd->column = lcd->old_column;
            break;

        case 0xE2:
            /*
             * Software reset (0xE2).
             *
             * Display RAM and settings (ADC, duty, etc.) are retained.
             * Matches MAME control_write(0xE2):
             * m_start_line = m_column = 0; m_page = 3;
             */
            lcd->start_line = 0;
            lcd->column = 0;
            lcd->page = 3;
            break;

        default:
            /*
             * Unknown or unsupported command.
             */
            break;
    }
}

/* -------------------------------------------------------------------------
 * Register reads
 * ------------------------------------------------------------------------- */

uint8_t sed1520_read(
    sed1520_t *lcd,
    uint8_t offset
)
{
    if (!lcd) {
        return 0xFF;
    }

	if (offset & 0x01) {
		uint8_t result;

		result = lcd->data;

		if (lcd->column < SED1520_PAGE_SIZE) {
			uint32_t address;

			address =
				sed1520_ddr_address(lcd);

			lcd->data =
				lcd->ddr[address];

			if (!lcd->modify_write) {
				lcd->column++;
			}
		} else {
			lcd->data = 0;
		}

		return result;
	}

    /*
     * Status register:
     *
     * bit 7: busy
     * bit 6: ADC direction
     * bit 5: display OFF indication
     *
     * The SED1520 status bit indicates display OFF when set, so invert the
     * internal lcd_on state.
     */
    return
        (uint8_t)(
            ((lcd->busy ? 1u : 0u) << 7) |
            ((lcd->adc ? 1u : 0u) << 6) |
            ((lcd->lcd_on ? 0u : 1u) << 5)
        );
}

/* -------------------------------------------------------------------------
 * Rendering
 * ------------------------------------------------------------------------- */

void sed1520_render(
    const sed1520_t *lcd,
    uint8_t *framebuffer,
    int y_offset
)
{
    const int visible_columns =
        61;

    int display_y;
    int x;

    if (!lcd || !framebuffer) {
        return;
    }

    /*
     * Display OFF produces a blank 61x32 half-screen.
     */
    if (!lcd->lcd_on) {
        int y;

        for (y = 0; y < 32; y++) {
            memset(
                &framebuffer[
                    (y_offset + y) *
                    visible_columns
                ],
                0,
                (size_t)visible_columns
            );
        }

        return;
    }

    /*
     * Static-drive mode forces all visible pixels on.
     */
    if (lcd->static_drive) {
        int y;

        for (y = 0; y < 32; y++) {
            memset(
                &framebuffer[
                    (y_offset + y) *
                    visible_columns
                ],
                1,
                (size_t)visible_columns
            );
        }

        return;
    }

    /*
     * Render the visible 61x32 region.
     *
     * Display RAM consists of four pages. Each page contains 80 columns,
     * with eight vertical pixels stored in each byte.
     *
     * start_line scrolls the 32-row source display vertically.
     * adc controls horizontal addressing direction.
     */
    for (display_y = 0;
         display_y < 32;
         display_y++) {
        int source_y;
        int page;
        int bit;

        source_y =
            (display_y + lcd->start_line) &
            0x1F;

        page =
            source_y >> 3;

        bit =
            source_y & 0x07;

        for (x = 0;
             x < visible_columns;
             x++) {
            int source_column;
            uint32_t address;
            uint8_t value;
            uint8_t pixel;

            /*
             * The Game Master exposes columns 0-60 as its visible
             * 61-column LCD area. ADC reversal changes direction within
             * that same window rather than selecting columns 79-19.
             */
			if (lcd->adc) {
				source_column =
					(SED1520_PAGE_SIZE - 1) - x;
			} else {
				source_column = x;
			}

            address =
                (uint32_t)(
                    page * SED1520_PAGE_SIZE +
                    source_column
                );

            if (address >= SED1520_DDR_SIZE) {
                value = 0;
            } else {
                value =
                    lcd->ddr[address];
            }

            pixel =
                (uint8_t)(
                    (value >> bit) & 0x01
                );

            framebuffer[
                (y_offset + display_y) *
                    visible_columns +
                x
            ] = pixel;
        }
    }
}