#pragma once

#include <stdbool.h>

/* LEDs and buzzer. Ready to use, nothing to do here. */

void outputs_init(void);

void led_alarm(bool on);
void led_ready(bool on);
void led_beam(bool on);
void led_setup(bool on);

void buzzer(bool on);   /* continuous tone while on */
