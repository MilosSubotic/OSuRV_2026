#pragma once

#include <stdint.h>

/*
 * The LCD as a Linux framebuffer, plus simple drawing. Ready to use, nothing to do here.
 *
 * Everything is drawn into a back buffer in RAM. Nothing appears on the screen until
 * fb_present() copies the whole back buffer to the display.
 */

typedef uint16_t color_t;                                   /* RGB565 */
#define RGB(r, g, b) ((color_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

int  fb_open(const char *device);
int  fb_open_memory(int width, int height);   /* no display, for testing on a PC */
void fb_close(void);
int  fb_width(void);
int  fb_height(void);
void fb_present(void);
int  fb_save_ppm(const char *path);           /* writes the back buffer to an image file */

void gfx_clear(color_t c);
void gfx_rect(int x, int y, int w, int h, color_t c);
void gfx_ellipse(int cx, int cy, int rx, int ry, color_t c);
void gfx_circle(int cx, int cy, int r, color_t c);
void gfx_text(int x, int y, const char *s, int scale, color_t c);   /* 5x7 font, A-Z 0-9 */
int  gfx_text_width(const char *s, int scale);
void gfx_text_centered(int cx, int y, const char *s, int scale, color_t c);
