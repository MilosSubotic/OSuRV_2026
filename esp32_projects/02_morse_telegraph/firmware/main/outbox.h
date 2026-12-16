#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "config.h"

/* The three levels of outgoing messages, most important first. */
typedef enum {
    LEVEL_DISTRESS = 0,
    LEVEL_SAFETY,
    LEVEL_PASSENGER,
    LEVEL_COUNT
} level_t;

typedef struct {
    level_t level;
    char    text[MSG_MAX_LEN];   /* letters, digits and spaces */
} msg_t;

void outbox_init(void);

/* Adds a message. Does not block: returns false if there is no room. */
bool outbox_put(level_t level, const char *text);

/* Takes the next message to send. Waits up to `wait` ticks. Returns false if
 * nothing arrived in that time. */
bool outbox_get(msg_t *out, TickType_t wait);

/* How many messages of this level are waiting. */
uint32_t outbox_waiting(level_t level);

const char *outbox_level_name(level_t level);
