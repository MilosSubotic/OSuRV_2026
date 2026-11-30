#pragma once

#include <stdint.h>

/*
 * Keeps the CPU busy for the given time, without giving it up.
 * Unlike vTaskDelay, the task stays in the Running state the whole time, so a
 * lower priority task on the same core gets no CPU at all.
 *
 * The time is measured on the wall clock (esp_timer). If the task is preempted
 * in the middle, the time it spent preempted counts too.
 */
void busy_wait_ms(uint32_t ms);
