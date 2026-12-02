#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * Statistics about task_H, shared between task_H (writes), task_wdt (reads and
 * resets) and task_ui (reads and prints).
 */
typedef struct {
    uint32_t h_jobs;              /* how many times H has run */
    int64_t  h_wait_max_us;       /* longest time H waited for the resource */
    int64_t  h_wait_sum_us;       /* sum of all waits, for the average */
    uint32_t h_missed;            /* deadlines missed in total */
    uint32_t h_missed_in_row;     /* deadlines missed in a row right now */
    uint32_t wdt_resets;          /* how many times task_wdt "reset" the system */
} stats_t;

void stats_init(void);

/* Called by task_H after each job. */
void stats_record_h(int64_t wait_us, bool missed_deadline);

/* Called by task_wdt. */
void stats_record_reset(void);

/* Returns a copy of the current statistics. */
stats_t stats_get(void);

/* Clears all statistics (e.g. when the mode changes). */
void stats_clear(void);
