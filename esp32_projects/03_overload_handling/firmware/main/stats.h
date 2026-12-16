#pragma once

#include <stdint.h>

/* Counters for the telemetry and the display. */
typedef struct {
    uint32_t imu_cycles;
    uint32_t imu_missed;        /* samples taken more than IMU_LATE_LIMIT_US late */
    int32_t  imu_late_max_us;   /* worst lateness since the last stats_reset_window() */
    uint32_t radar_irqs;
    uint32_t radar_done;
    uint32_t radar_dropped;
    uint32_t alarms_1202;
} stats_t;

void stats_imu(int32_t late_us);
void stats_radar_irq(void);
void stats_radar_done(void);
void stats_radar_dropped(void);
void stats_alarm_1202(void);

stats_t stats_get(void);
void stats_reset_window(void);   /* clears imu_late_max_us */
