#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "outbox.h"

/* What the display shows. Written by several tasks, read by display_task. */
typedef struct {
    char     rx[RX_TEXT_LEN];     /* text decoded from the key, newest at the end */
    bool     sending;             /* is tx_task sending a message right now */
    msg_t    tx;                  /* the message being sent */
    uint32_t dropped;             /* passenger telegrams that found the outbox full */
} status_t;

void status_init(void);

void status_rx_append(char c);          /* key_task: one decoded character */
void status_tx_start(const msg_t *m);   /* tx_task: started a message */
void status_tx_done(void);              /* tx_task: finished a message */
void status_count_drop(void);           /* traffic_task: outbox was full */

/* Returns a copy for display_task. */
status_t status_get(void);
