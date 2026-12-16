#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The "rendezvous radar": a hardware timer that, while the radar is on, fires spurious
 * interrupts at random intervals (RADAR_MIN_US to RADAR_MAX_US). Each interrupt brings one
 * radar job that needs RADAR_JOB_US of CPU time.
 */

typedef struct {
    uint32_t seq;      /* job number */
    int64_t  t_us;     /* when the interrupt came */
} radar_job_t;

void radar_init(void);         /* call from a task on CORE_APP: the interrupt runs on that core */
void radar_set_on(bool on);
bool radar_is_on(void);

/* Burns RADAR_JOB_US of CPU time, with the yellow trace pin high. */
void radar_do_job(const radar_job_t *job);
