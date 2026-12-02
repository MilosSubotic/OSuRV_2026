#pragma once

/*
 * Protection of the shared resource (the display).
 *
 * The three modes differ only in how the resource is locked. Tasks call
 * resource_lock() and resource_unlock() and never need to know which mode is
 * active.
 */

typedef enum {
    MODE_A_BINARY_SEMAPHORE = 0,
    MODE_B_MUTEX,
    MODE_C_PRIORITY_CEILING,
    MODE_COUNT
} lock_mode_t;

/* Creates whatever the modes need. Called once from app_main. */
void resource_init(void);

/* Switches to another mode. Called by task_ui. */
void resource_set_mode(lock_mode_t mode);
lock_mode_t resource_get_mode(void);
const char *resource_mode_name(lock_mode_t mode);

/* Blocks until the calling task owns the resource. */
void resource_lock(void);

/* Releases the resource. Must be called by the task that locked it. */
void resource_unlock(void);
