#pragma once

/*
 * The shared resource: the OLED display.
 *
 * For now this is a stand-in that only takes the right amount of time, so the
 * project works without a display connected. Replace the bodies in display.c
 * with a real driver once you know which display you have (SSD1306 is
 * supported by esp_lcd in ESP-IDF).
 *
 * These functions do NOT protect the display. Whoever calls them must hold the
 * resource (see resource.h).
 */

void display_init(void);

/* Redraws the whole screen. Takes about L_HOLD_MS. Used by task_L. */
void display_draw_screen(void);

/* Writes one line. Takes about H_HOLD_MS. Used by task_H. */
void display_write_line(const char *text);
