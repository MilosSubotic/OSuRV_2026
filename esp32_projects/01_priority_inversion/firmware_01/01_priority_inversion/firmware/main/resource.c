#include "resource.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

static lock_mode_t s_mode = MODE_A_BINARY_SEMAPHORE;

void resource_init(void)
{
    /* TODO: create the synchronization objects the three modes need. */
}

void resource_set_mode(lock_mode_t mode)
{
    /* TODO: think about what happens if the mode changes while a task is
     * holding the resource or waiting for it. Make the switch safe. */
    s_mode = mode;
}

lock_mode_t resource_get_mode(void)
{
    return s_mode;
}

const char *resource_mode_name(lock_mode_t mode)
{
    switch (mode) {
    case MODE_A_BINARY_SEMAPHORE: return "A (binary semaphore)";
    case MODE_B_MUTEX:            return "B (mutex)";
    case MODE_C_PRIORITY_CEILING: return "C (priority ceiling)";
    default:                      return "?";
    }
}

void resource_lock(void)
{
    switch (s_mode) {
    case MODE_A_BINARY_SEMAPHORE:
        /* TODO: mode A */
        break;
    case MODE_B_MUTEX:
        /* TODO: mode B */
        break;
    case MODE_C_PRIORITY_CEILING:
        /* TODO: mode C. FreeRTOS does not have it, you implement it. */
        break;
    default:
        break;
    }
}

void resource_unlock(void)
{
    switch (s_mode) {
    case MODE_A_BINARY_SEMAPHORE:
        /* TODO: mode A */
        break;
    case MODE_B_MUTEX:
        /* TODO: mode B */
        break;
    case MODE_C_PRIORITY_CEILING:
        /* TODO: mode C */
        break;
    default:
        break;
    }
}
