#include "display.h"

#include <inttypes.h>
#include <stdio.h>

void display_init(void)
{
    /* TODO (later): initialize the OLED over I2C. */
}

void display_show(const status_t *s)
{
    printf("RX: %-30.30s | wait D %2" PRIu32 " S %2" PRIu32 " P %2" PRIu32
           " | dropped %3" PRIu32 " | TX ",
           s->rx,
           outbox_waiting(LEVEL_DISTRESS),
           outbox_waiting(LEVEL_SAFETY),
           outbox_waiting(LEVEL_PASSENGER),
           s->dropped);
    if (s->sending) {
        printf("%s: %s\n", outbox_level_name(s->tx.level), s->tx.text);
    } else {
        printf("-\n");
    }
}
