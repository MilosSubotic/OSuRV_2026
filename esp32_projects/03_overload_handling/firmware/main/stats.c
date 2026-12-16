#include "stats.h"

#include "config.h"

/*
 * TODO: these counters are changed by several tasks and by the radar interrupt, and read by
 * others. Protect them. Note that some of these functions are called from an interrupt.
 */
static stats_t s;

void stats_imu(int32_t late_us)
{
    s.imu_cycles++;
    if (late_us > IMU_LATE_LIMIT_US) s.imu_missed++;
    if (late_us > s.imu_late_max_us) s.imu_late_max_us = late_us;
}

void stats_radar_irq(void)     { s.radar_irqs++; }
void stats_radar_done(void)    { s.radar_done++; }
void stats_radar_dropped(void) { s.radar_dropped++; }
void stats_alarm_1202(void)    { s.alarms_1202++; }

stats_t stats_get(void)
{
    return s;
}

void stats_reset_window(void)
{
    s.imu_late_max_us = 0;
}
