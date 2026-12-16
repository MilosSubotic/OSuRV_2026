#include "radar.h"

#include "driver/gptimer.h"
#include "esp_attr.h"
#include "esp_random.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "config.h"
#include "outputs.h"
#include "stats.h"

static gptimer_handle_t s_timer;
static volatile bool s_on;
static uint32_t s_seq;

void radar_do_job(const radar_job_t *job)
{
    (void)job;
    TRACE_ON(PIN_TRACE_RADAR);
    esp_rom_delay_us(RADAR_JOB_US);
    TRACE_OFF(PIN_TRACE_RADAR);
}

static bool IRAM_ATTR radar_isr(gptimer_handle_t timer, const gptimer_alarm_event_data_t *ev,
                                void *arg)
{
    (void)arg;
    radar_job_t job = { .seq = s_seq++, .t_us = esp_timer_get_time() };
    stats_radar_irq();

    /*
     * TODO: this is wrong on purpose. The whole radar job runs inside the interrupt routine,
     * so for 2 ms nothing else on this core can run, not even imu_task.
     *
     * The interrupt routine must only schedule the job: put it into a queue with RADAR_SLOTS
     * slots and return. radar_task does the work. When there is no free slot, the job is
     * dropped and the executive must learn about it: that is alarm 1202.
     */
    radar_do_job(&job);
    stats_radar_done();

    /* next spurious interrupt after a random pause */
    const uint32_t gap = RADAR_MIN_US + esp_random() % (RADAR_MAX_US - RADAR_MIN_US + 1);
    const gptimer_alarm_config_t next = { .alarm_count = ev->alarm_value + gap };
    gptimer_set_alarm_action(timer, &next);
    return false;   /* return true if a higher-priority task was woken (see FromISR calls) */
}

void radar_init(void)
{
    const gptimer_config_t cfg = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000000,   /* 1 tick = 1 us */
    };
    ESP_ERROR_CHECK(gptimer_new_timer(&cfg, &s_timer));
    const gptimer_event_callbacks_t cbs = { .on_alarm = radar_isr };
    ESP_ERROR_CHECK(gptimer_register_event_callbacks(s_timer, &cbs, NULL));
    ESP_ERROR_CHECK(gptimer_enable(s_timer));
}

void radar_set_on(bool on)
{
    if (on == s_on) return;
    if (on) {
        ESP_ERROR_CHECK(gptimer_set_raw_count(s_timer, 0));
        const gptimer_alarm_config_t first = { .alarm_count = RADAR_MAX_US };
        ESP_ERROR_CHECK(gptimer_set_alarm_action(s_timer, &first));
        ESP_ERROR_CHECK(gptimer_start(s_timer));
    } else {
        ESP_ERROR_CHECK(gptimer_stop(s_timer));
    }
    s_on = on;
}

bool radar_is_on(void)
{
    return s_on;
}
