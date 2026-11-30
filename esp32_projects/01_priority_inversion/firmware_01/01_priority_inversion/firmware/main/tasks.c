#include "tasks.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#include "esp_random.h"
#include "esp_timer.h"

#include "busy.h"
#include "config.h"
#include "display.h"
#include "resource.h"
#include "stats.h"
#include "trace.h"

static TaskHandle_t s_task_L;
static TaskHandle_t s_task_M;
static TaskHandle_t s_task_H;
static TaskHandle_t s_task_wdt;
static TaskHandle_t s_task_ui;

/* -------------------------------------------------------------------------- */
/* task_L: low priority, holds the display for a long time                    */
/* -------------------------------------------------------------------------- */
static void task_L(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        TRACE_ON(PIN_LED_L);

        resource_lock();
        display_draw_screen();
        resource_unlock();

        TRACE_OFF(PIN_LED_L);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(L_PERIOD_MS));
    }
}

/* -------------------------------------------------------------------------- */
/* task_M: medium priority, never touches the display, burns CPU              */
/* -------------------------------------------------------------------------- */
static void task_M(void *arg)
{
    (void)arg;

    for (;;) {
        /*
         * TODO: M must start working while L is holding the display.
         * Right now it just runs every 700 ms, so it only sometimes hits the
         * moment when L holds the display. Make it happen every time.
         */
        vTaskDelay(pdMS_TO_TICKS(700));

        const uint32_t busy_ms =
            M_BUSY_MIN_MS + esp_random() % (M_BUSY_MAX_MS - M_BUSY_MIN_MS + 1);

        TRACE_ON(PIN_LED_M);
        busy_wait_ms(busy_ms);
        TRACE_OFF(PIN_LED_M);
    }
}

/* -------------------------------------------------------------------------- */
/* task_H: high priority, periodic, short use of the display                   */
/* -------------------------------------------------------------------------- */
static void task_H(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        const int64_t release_us = esp_timer_get_time();
        TRACE_ON(PIN_LED_H);

        const int64_t before_lock_us = esp_timer_get_time();
        resource_lock();
        const int64_t wait_us = esp_timer_get_time() - before_lock_us;

        display_write_line("H was here");
        resource_unlock();

        TRACE_OFF(PIN_LED_H);
        const int64_t response_us = esp_timer_get_time() - release_us;
        const bool missed = response_us > (int64_t)H_DEADLINE_MS * 1000;

        /* Do not print anything from here: printf is slow and would distort
         * the measurement. task_ui prints the statistics. */
        stats_record_h(wait_us, missed);

        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(H_PERIOD_MS));
    }
}

/* -------------------------------------------------------------------------- */
/* task_wdt: watches H                                                         */
/* -------------------------------------------------------------------------- */
static void task_wdt(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        /*
         * TODO: if H has missed WDT_MISS_LIMIT deadlines in a row:
         *   - turn on the red LED (PIN_LED_WDT),
         *   - count a "reset" (stats_record_reset),
         *   - bring the system back to its initial state.
         * Decide what "initial state" means and how long the red LED stays on.
         */

        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(WDT_CHECK_MS));
    }
}

/* -------------------------------------------------------------------------- */
/* task_ui: mode button and statistics                                         */
/* -------------------------------------------------------------------------- */
static void print_stats(void)
{
    const stats_t s = stats_get();
    const int64_t avg_us = s.h_jobs ? s.h_wait_sum_us / s.h_jobs : 0;

    printf("mode %-22s | H jobs %6" PRIu32 " | wait max %7" PRId64 " us"
           " avg %6" PRId64 " us | missed %5" PRIu32 " | resets %3" PRIu32 "\n",
           resource_mode_name(resource_get_mode()),
           s.h_jobs, s.h_wait_max_us, avg_us, s.h_missed, s.wdt_resets);
}

static void task_ui(void *arg)
{
    (void)arg;
    int64_t last_press_us = 0;

    for (;;) {
        /* Wakes up when the button interrupt signals it, or after
         * UI_STATS_PERIOD_MS, whichever comes first. */
        const uint32_t presses =
            ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(UI_STATS_PERIOD_MS));

        if (presses > 0) {
            const int64_t now_us = esp_timer_get_time();
            if (now_us - last_press_us > (int64_t)UI_DEBOUNCE_MS * 1000) {
                last_press_us = now_us;
                const lock_mode_t next =
                    (lock_mode_t)((resource_get_mode() + 1) % MODE_COUNT);
                resource_set_mode(next);
                stats_clear();
                printf("\n>>> switched to mode %s\n", resource_mode_name(next));
            }
            continue;
        }

        print_stats();
    }
}

/* -------------------------------------------------------------------------- */

void tasks_start(void)
{
    xTaskCreatePinnedToCore(task_ui,  "task_ui",  STACK_SIZE, NULL, PRIO_UI,  &s_task_ui,  CORE_SUPPORT);
    xTaskCreatePinnedToCore(task_wdt, "task_wdt", STACK_SIZE, NULL, PRIO_WDT, &s_task_wdt, CORE_SUPPORT);

    xTaskCreatePinnedToCore(task_L, "task_L", STACK_SIZE, NULL, PRIO_L, &s_task_L, CORE_EXPERIMENT);
    xTaskCreatePinnedToCore(task_M, "task_M", STACK_SIZE, NULL, PRIO_M, &s_task_M, CORE_EXPERIMENT);
    xTaskCreatePinnedToCore(task_H, "task_H", STACK_SIZE, NULL, PRIO_H, &s_task_H, CORE_EXPERIMENT);
}

TaskHandle_t tasks_ui_handle(void)
{
    return s_task_ui;
}
