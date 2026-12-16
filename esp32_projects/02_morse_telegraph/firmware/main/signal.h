#pragma once

#include <stdbool.h>
#include "outbox.h"

/*
 * The transmitter: lamp (red LED) and buzzer, plus the three level LEDs.
 * Ready to use, nothing to do here. Only tx_task should call these.
 */

void signal_init(void);

void signal_on(void);    /* lamp on, tone on */
void signal_off(void);   /* lamp off, tone off */

/* Level LED: shows which level tx_task is sending right now. */
void signal_level(level_t level, bool on);
