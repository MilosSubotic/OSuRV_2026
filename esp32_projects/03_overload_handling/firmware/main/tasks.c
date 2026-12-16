#include "tasks.h"

#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#include "attitude.h"
#include "config.h"
#include "display.h"
#include "i2c_bus.h"
#include "mpu6050.h"
#include "oled.h"
#include "outputs.h"
#include "radar.h"
#include "stats.h"

/* TODO: shared between tasks without any protection. */
static attitude_t g_attitude;
static volatile bool g_alarm_1202;

/* -------------------------------------------------------------------------- */
/* imu_task: the attitude loop, 100 Hz, must never miss a deadline            */
/* -------------------------------------------------------------------------- */
static void imu_task(void *arg)
{
    (void)arg;
    imu_sample_t s;
    TickType_t wake = xTaskGetTickCount();
    int64_t expected_us = esp_timer_get_time();
    int64_t last_us = expected_us;

    for (;;) {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(IMU_PERIOD_MS));
        expected_us += IMU_PERIOD_MS * 1000;

        const int64_t now = esp_timer_get_time();
        TRACE_ON(PIN_TRACE_IMU);
        if (mpu6050_read(&s)) {
            attitude_update(&g_attitude, &s, (now - last_us) / 1e6f);
        }
        TRACE_OFF(PIN_TRACE_IMU);
        last_us = now;

        /* how late this sample was, compared to its slot */
        stats_imu((int32_t)(now - expected_us));
    }
}

/* -------------------------------------------------------------------------- */
/* executive_task: watches the load, raises 1202, sheds work                  */
/* -------------------------------------------------------------------------- */
static void executive_task(void *arg)
{
    (void)arg;

    for (;;) {
        /*
         * TODO: learn about overload (no free radar slot, or imu_task getting late), then:
         *   - raise alarm 1202: red LED, buzzer, "1202" on the display (g_alarm_1202),
         *   - shed work: drop the waiting radar jobs, slow the display down, and if needed
         *     stop the radar interrupt for a while,
         *   - when the load has been normal for a while (about 2 s), go back to normal.
         * imu_task must keep its 100 Hz in every situation.
         */
        vTaskDelay(portMAX_DELAY);
    }
}

/* -------------------------------------------------------------------------- */
/* display_task: artificial horizon, about 20 frames per second               */
/* -------------------------------------------------------------------------- */
static void display_task(void *arg)
{
    (void)arg;
    TickType_t wake = xTaskGetTickCount();

    for (;;) {
        const attitude_t a = g_attitude;
        display_draw(&a, radar_is_on(), g_alarm_1202, stats_get().imu_missed);

        TRACE_ON(PIN_TRACE_DISPLAY);
        oled_flush();          /* 8 pages over the shared I2C bus, about 23 ms in total */
        TRACE_OFF(PIN_TRACE_DISPLAY);

        vTaskDelayUntil(&wake, pdMS_TO_TICKS(DISPLAY_PERIOD_MS));
    }
}

/* -------------------------------------------------------------------------- */
/* radar_task: processes the radar jobs                                       */
/* -------------------------------------------------------------------------- */
static void radar_task(void *arg)
{
    (void)arg;

    for (;;) {
        /*
         * TODO: take the next job from the radar queue and run it with radar_do_job(),
         * then count it with stats_radar_done(). Right now the interrupt does the work itself.
         */
        vTaskDelay(portMAX_DELAY);
    }
}

/* -------------------------------------------------------------------------- */
/* button_task: the radar switch (button M)                                   */
/* -------------------------------------------------------------------------- */
static void button_task(void *arg)
{
    (void)arg;
    bool was = false;

    for (;;) {
        const bool pressed = gpio_get_level(PIN_RADAR_SWITCH) == 0;
        if (pressed && !was) {
            radar_set_on(!radar_is_on());
            printf(">>> radar %s\n", radar_is_on() ? "ON" : "OFF");
        }
        was = pressed;
        vTaskDelay(pdMS_TO_TICKS(30));
    }
}

/* -------------------------------------------------------------------------- */
/* telemetry_task: once a second over the serial port                         */
/* -------------------------------------------------------------------------- */
static void telemetry_task(void *arg)
{
    (void)arg;
    TickType_t wake = xTaskGetTickCount();

    for (;;) {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(TELEMETRY_PERIOD_MS));
        const stats_t s = stats_get();
        stats_reset_window();
        printf("P %6.1f R %6.1f | imu late max %6ld us, missed %5lu | radar %-3s irq %6lu "
               "done %6lu dropped %6lu | 1202 x%lu\n",
               g_attitude.pitch, g_attitude.roll, (long)s.imu_late_max_us,
               (unsigned long)s.imu_missed, radar_is_on() ? "ON" : "off",
               (unsigned long)s.radar_irqs, (unsigned long)s.radar_done,
               (unsigned long)s.radar_dropped, (unsigned long)s.alarms_1202);
    }
}

/* -------------------------------------------------------------------------- */

static void init_task(void *arg)
{
    (void)arg;

    outputs_init();
    const gpio_config_t sw = {
        .pin_bit_mask = 1ULL << PIN_RADAR_SWITCH,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&sw);

    i2c_bus_init();
    if (oled_init()) {
        oled_text(16, 24, "CALIBRATING", 1);
        oled_flush();
    }
    if (!mpu6050_init()) {
        printf("No MPU6050, stopping.\n");
        vTaskDelete(NULL);
    }
    attitude_calibrate();       /* keep the board still for about 1 s */
    radar_init();               /* runs on this core, CORE_APP */

    xTaskCreatePinnedToCore(imu_task,       "imu",       STACK_SIZE, NULL, PRIO_IMU,       NULL, CORE_APP);
    xTaskCreatePinnedToCore(executive_task, "executive", STACK_SIZE, NULL, PRIO_EXECUTIVE, NULL, CORE_APP);
    xTaskCreatePinnedToCore(display_task,   "display",   STACK_SIZE, NULL, PRIO_DISPLAY,   NULL, CORE_APP);
    xTaskCreatePinnedToCore(button_task,    "button",    STACK_SIZE, NULL, PRIO_BUTTON,    NULL, CORE_APP);
    xTaskCreatePinnedToCore(radar_task,     "radar",     STACK_SIZE, NULL, PRIO_RADAR,     NULL, CORE_APP);
    xTaskCreatePinnedToCore(telemetry_task, "telemetry", STACK_SIZE, NULL, PRIO_TELEMETRY, NULL, CORE_APP);

    vTaskDelete(NULL);
}

void tasks_start(void)
{
    xTaskCreatePinnedToCore(init_task, "init", STACK_SIZE, NULL, PRIO_IMU, NULL, CORE_APP);
}
