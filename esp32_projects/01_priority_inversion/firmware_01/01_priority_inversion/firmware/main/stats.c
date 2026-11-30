#include "stats.h"

#include <string.h>

/*
 * TODO: three tasks use s_stats at the same time. As written, nothing protects
 * it. Fix that, and keep in mind that task_H must never wait long here.
 */
static stats_t s_stats;

void stats_init(void)
{
    memset(&s_stats, 0, sizeof(s_stats));
}

void stats_record_h(int64_t wait_us, bool missed_deadline)
{
    s_stats.h_jobs++;
    s_stats.h_wait_sum_us += wait_us;
    if (wait_us > s_stats.h_wait_max_us) {
        s_stats.h_wait_max_us = wait_us;
    }
    if (missed_deadline) {
        s_stats.h_missed++;
        s_stats.h_missed_in_row++;
    } else {
        s_stats.h_missed_in_row = 0;
    }
}

void stats_record_reset(void)
{
    s_stats.wdt_resets++;
    s_stats.h_missed_in_row = 0;
}

stats_t stats_get(void)
{
    return s_stats;
}

void stats_clear(void)
{
    memset(&s_stats, 0, sizeof(s_stats));
}
