#pragma once

#include <stdbool.h>
#include "attitude.h"

/* Draws the artificial horizon and the status into the OLED frame buffer. Ready to use. */
void display_draw(const attitude_t *a, bool radar_on, bool alarm_1202, unsigned missed);
