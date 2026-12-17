#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The six shield buttons through the Linux GPIO character device (/dev/gpiochip0).
 * Ready to use, nothing to do here.
 *
 * There are two ways to use the buttons, and a line can be used only one way at a time:
 *
 *   1. polling:  buttons_poll_init() once, then buttons_poll() reads all six levels now.
 *   2. events:   button_event_open() per button, then button_event_read() blocks until the
 *                button changes and tells you when it happened, timestamped by the kernel in
 *                the GPIO interrupt (CLOCK_MONOTONIC, ns).
 */

enum { BTN_A, BTN_B, BTN_C, BTN_D, BTN_E, BTN_F, BTN_COUNT };

typedef struct {
    int      button;     /* BTN_A ... BTN_F */
    bool     pressed;    /* true = pressed, false = released */
    uint64_t t_ns;       /* kernel timestamp of the edge, CLOCK_MONOTONIC */
} button_event_t;

/* Opens the GPIO chip and powers the shield (see GPIO_SHIELD_POWER). Call first. */
int  buttons_init(void);
void buttons_close(void);

/* 1. polling */
int  buttons_poll_init(void);
int  buttons_poll(bool pressed[BTN_COUNT]);

/* 2. events: returns a file descriptor (usable with poll/select) or -1 */
int  button_event_open(int button);
int  button_event_read(int fd, int button, button_event_t *ev);   /* blocks; 0 = ok */

const char *button_name(int button);
