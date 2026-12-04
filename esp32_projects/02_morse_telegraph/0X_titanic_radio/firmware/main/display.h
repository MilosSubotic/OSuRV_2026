#pragma once

#include "status.h"

/*
 * The display.
 *
 * For now this is a stand-in that prints the screen to the serial port, so the
 * project works without the OLED. Replace the body of display_show() with a
 * real driver later (SSD1306 is supported by esp_lcd in ESP-IDF; the pins are
 * in config.h).
 *
 * The display does NOT protect itself. Use it from one task only, or protect it.
 */

void display_init(void);

void display_show(const status_t *s);
