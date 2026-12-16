#include "status.h"

#include <string.h>

/* TODO: several tasks change s_status, and display_task reads it. Protect it. */
static status_t s_status;

void status_init(void)
{
    memset(&s_status, 0, sizeof s_status);
}

void status_rx_append(char c)
{
    size_t len = strlen(s_status.rx);
    if (len >= sizeof s_status.rx - 1) {
        /* full: drop the oldest character */
        memmove(s_status.rx, s_status.rx + 1, len);
        len--;
    }
    s_status.rx[len] = c;
    s_status.rx[len + 1] = '\0';
}

void status_tx_start(const msg_t *m)
{
    s_status.tx = *m;
    s_status.sending = true;
}

void status_tx_done(void)
{
    s_status.sending = false;
}

void status_count_drop(void)
{
    s_status.dropped++;
}

status_t status_get(void)
{
    return s_status;
}
