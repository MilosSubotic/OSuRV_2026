#pragma once

#include <stdbool.h>

/*
 * 128x64 OLED (SSD1306 or SH1106) over the shared I2C bus. Ready to use.
 *
 * Drawing functions only change a frame buffer in RAM. Nothing goes to the display until
 * oled_flush() or oled_flush_page(). The whole frame is 8 pages of 128 bytes; sending one page
 * takes about 3 ms at 400 kHz, the whole frame about 23 ms.
 */

#define OLED_W 128
#define OLED_H 64
#define OLED_PAGES 8

bool oled_init(void);
void oled_clear(void);
void oled_pixel(int x, int y);
void oled_line(int x0, int y0, int x1, int y1);
void oled_text(int x, int y, const char *s, int scale);   /* 5x7 font, upper case and digits */

void oled_flush_page(int page);   /* sends one page (8 rows) */
void oled_flush(void);            /* sends all 8 pages, one after the other */
