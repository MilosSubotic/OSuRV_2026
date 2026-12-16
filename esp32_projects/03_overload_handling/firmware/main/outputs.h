#pragma once

#include <stdbool.h>
#include "driver/gpio.h"

/* Trace pins, alarm LED and buzzer. Ready to use, nothing to do here. */

void outputs_init(void);

#define TRACE_ON(pin)   gpio_set_level((pin), 1)
#define TRACE_OFF(pin)  gpio_set_level((pin), 0)

void alarm_led(bool on);
void buzzer(bool on);
