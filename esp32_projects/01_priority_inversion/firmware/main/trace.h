#pragma once

#include "driver/gpio.h"

/*
 * Trace pins. Each of H, M and L sets its pin high when it starts working and
 * low when it finishes. The same pins drive the LEDs, so a logic analyzer or an
 * oscilloscope on these pins shows which task was running and when.
 */
#define TRACE_ON(pin)   gpio_set_level((pin), 1)
#define TRACE_OFF(pin)  gpio_set_level((pin), 0)

/* Configures all LED pins as outputs and turns them off. */
void trace_init(void);
