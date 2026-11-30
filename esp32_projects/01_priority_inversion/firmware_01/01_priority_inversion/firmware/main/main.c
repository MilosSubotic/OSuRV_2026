/*
 * Project 1: Mars Pathfinder (priority inversion)
 *
 * Starting point for the project. It builds and runs as is: tasks L, M and H
 * blink their LEDs and task_ui prints statistics every 2 s. The interesting
 * parts are marked with TODO.
 *
 *   config.h     pins, priorities, periods
 *   trace.h      TRACE_ON / TRACE_OFF for the LEDs and the logic analyzer
 *   busy.c       busy_wait_ms(): keeps the CPU busy
 *   display.c    the shared resource (a stand-in until the OLED arrives)
 *   resource.c   locking in modes A, B and C              <- TODO
 *   stats.c      statistics shared between tasks          <- TODO
 *   button.c     mode button interrupt                    <- TODO
 *   tasks.c      task_L, task_M, task_H, task_wdt, task_ui <- TODO
 */

#include "button.h"
#include "config.h"
#include "display.h"
#include "resource.h"
#include "stats.h"
#include "tasks.h"
#include "trace.h"

void trace_init(void)
{
    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << PIN_LED_H) | (1ULL << PIN_LED_M) |
                        (1ULL << PIN_LED_L) | (1ULL << PIN_LED_WDT),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));

    TRACE_OFF(PIN_LED_H);
    TRACE_OFF(PIN_LED_M);
    TRACE_OFF(PIN_LED_L);
    TRACE_OFF(PIN_LED_WDT);
}

void app_main(void)
{
    trace_init();
    display_init();
    resource_init();
    stats_init();

    tasks_start();
    button_init(tasks_ui_handle());
}
