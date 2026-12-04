#include "tasks.h"

#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_random.h"

#include "config.h"
#include "display.h"
#include "key.h"
#include "morse.h"
#include "outbox.h"
#include "signal.h"
#include "status.h"

/* -------------------------------------------------------------------------- */
/* key_task: turns key presses into letters                                   */
/* -------------------------------------------------------------------------- */
static void key_task(void *arg)
{
    (void)arg;
    key_event_t ev;

    for (;;) {
        /*
         * TODO: the key interrupt sends an event on every press and release.
         * From the times between them:
         *   - ignore edges closer than KEY_DEBOUNCE_MS (contact bounce),
         *   - a short press is a dot, a long one a dash (compare with DOT_MS),
         *   - a pause of about LETTER_GAP_MS ends a letter: decode it with
         *     morse_decode() and pass it to status_rx_append(),
         *   - a pause of about WORD_GAP_MS ends a word (append a space),
         *   - a press longer than KEY_LONG_PRESS_MS sends SOS as a distress
         *     message.
         *
         * Note: the end of a letter is a pause, and a pause produces no edge.
         * Think about how key_task notices it.
         */
        if (xQueueReceive(key_queue(), &ev, portMAX_DELAY) == pdTRUE) {
            /* TODO */
        }
    }
}

/* -------------------------------------------------------------------------- */
/* tx_task: sends the messages from the outbox in Morse code                  */
/* -------------------------------------------------------------------------- */
static void send_letter(char c)
{
    const char *code = morse_encode(c);
    if (code == NULL) return;   /* no Morse code for this character */

    for (const char *p = code; *p; p++) {
        signal_on();
        vTaskDelay(pdMS_TO_TICKS(*p == '.' ? DOT_MS : DASH_MS));
        signal_off();
        vTaskDelay(pdMS_TO_TICKS(SYMBOL_GAP_MS));
    }
    /* SYMBOL_GAP_MS already passed, wait for the rest of the letter gap */
    vTaskDelay(pdMS_TO_TICKS(LETTER_GAP_MS - SYMBOL_GAP_MS));
}

static void tx_task(void *arg)
{
    (void)arg;
    msg_t m;

    for (;;) {
        if (!outbox_get(&m, portMAX_DELAY)) continue;

        status_tx_start(&m);
        signal_level(m.level, true);

        for (const char *p = m.text; *p; p++) {
            if (*p == ' ') {
                /* LETTER_GAP_MS already passed after the previous letter */
                vTaskDelay(pdMS_TO_TICKS(WORD_GAP_MS - LETTER_GAP_MS));
                continue;
            }
            send_letter(*p);

            /*
             * TODO: a distress message must start within one letter of being
             * requested, even in the middle of a long passenger telegram.
             * Decide what happens to the interrupted telegram.
             */
        }

        signal_level(m.level, false);
        status_tx_done();
        vTaskDelay(pdMS_TO_TICKS(WORD_GAP_MS));
    }
}

/* -------------------------------------------------------------------------- */
/* traffic_task: the passengers keep the radio room busy                      */
/* -------------------------------------------------------------------------- */
static const char *const TELEGRAMS[] = {
    "ARRIVING WEDNESDAY MEET ME AT PIER",
    "BUY STEEL SELL RAILWAYS",
    "WEATHER FINE ALL WELL",
    "BOOK ROOMS AT WALDORF FOR FOUR",
    "HAPPY BIRTHDAY MOTHER",
    "SEND MONEY TO NEW YORK OFFICE",
    "DINNER WITH ASTOR TONIGHT",
};
#define TELEGRAM_COUNT (sizeof TELEGRAMS / sizeof TELEGRAMS[0])

static void traffic_task(void *arg)
{
    (void)arg;

    for (;;) {
        const uint32_t pause_ms =
            TRAFFIC_MIN_MS + esp_random() % (TRAFFIC_MAX_MS - TRAFFIC_MIN_MS + 1);
        vTaskDelay(pdMS_TO_TICKS(pause_ms));

        const char *text = TELEGRAMS[esp_random() % TELEGRAM_COUNT];
        if (!outbox_put(LEVEL_PASSENGER, text)) {
            status_count_drop();
        }
    }
}

/* -------------------------------------------------------------------------- */
/* display_task: shows the state of the radio room                            */
/* -------------------------------------------------------------------------- */
static void display_task(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        const status_t s = status_get();
        display_show(&s);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(DISPLAY_PERIOD_MS));
    }
}

/* -------------------------------------------------------------------------- */
/* net_task: talks to the second board (higher grade)                         */
/* -------------------------------------------------------------------------- */
static void net_task(void *arg)
{
    (void)arg;

    for (;;) {
        /*
         * TODO (higher grade): bring up Ethernet and exchange messages with
         * the second board. A message that arrives over the network goes into
         * the outbox at its level, like any other.
         */
        vTaskDelay(portMAX_DELAY);
    }
}

/* -------------------------------------------------------------------------- */

void tasks_start(void)
{
    xTaskCreatePinnedToCore(key_task,     "key_task",     STACK_SIZE, NULL, PRIO_KEY,     NULL, CORE_RADIO);
    xTaskCreatePinnedToCore(tx_task,      "tx_task",      STACK_SIZE, NULL, PRIO_TX,      NULL, CORE_RADIO);
    xTaskCreatePinnedToCore(traffic_task, "traffic_task", STACK_SIZE, NULL, PRIO_TRAFFIC, NULL, CORE_RADIO);
    xTaskCreatePinnedToCore(display_task, "display_task", STACK_SIZE, NULL, PRIO_DISPLAY, NULL, CORE_RADIO);
    xTaskCreatePinnedToCore(net_task,     "net_task",     STACK_SIZE, NULL, PRIO_NET,     NULL, CORE_NET);
}
