#include "outbox.h"

#include <string.h>
#include "freertos/queue.h"

/*
 * TODO: this is the heart of the project.
 *
 * Right now all messages go into ONE queue, first in first out, and the level
 * is only a label. A distress call waits behind every passenger telegram that
 * came before it, exactly like on the Titanic.
 *
 * Change it so that outbox_get() always returns a message from the most
 * important level that is not empty. You may change everything inside this
 * file, as long as the functions in outbox.h keep working.
 */

static QueueHandle_t s_queue;

/* TODO: these counters are changed by several tasks. */
static uint32_t s_waiting[LEVEL_COUNT];

static const char *const NAMES[LEVEL_COUNT] = { "DISTRESS", "SAFETY", "PASSENGER" };

void outbox_init(void)
{
    s_queue = xQueueCreate(OUTBOX_LEN, sizeof(msg_t));
    configASSERT(s_queue);
}

bool outbox_put(level_t level, const char *text)
{
    msg_t m = { .level = level };
    strncpy(m.text, text, sizeof m.text - 1);

    if (xQueueSend(s_queue, &m, 0) != pdTRUE) {
        return false;
    }
    s_waiting[level]++;
    return true;
}

bool outbox_get(msg_t *out, TickType_t wait)
{
    if (xQueueReceive(s_queue, out, wait) != pdTRUE) {
        return false;
    }
    s_waiting[out->level]--;
    return true;
}

uint32_t outbox_waiting(level_t level)
{
    return s_waiting[level];
}

const char *outbox_level_name(level_t level)
{
    return level < LEVEL_COUNT ? NAMES[level] : "?";
}
