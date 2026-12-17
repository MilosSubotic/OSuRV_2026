#include "buttons.h"

#include <errno.h>
#include <fcntl.h>
#include <linux/gpio.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "config.h"

static const unsigned s_gpio[BTN_COUNT] = {
    GPIO_BTN_A, GPIO_BTN_B, GPIO_BTN_C, GPIO_BTN_D, GPIO_BTN_E, GPIO_BTN_F,
};
static int s_chip = -1;
static int s_poll_fd = -1;
static int s_power_fd = -1;

int buttons_init(void)
{
    s_chip = open(GPIO_CHIP, O_RDWR | O_CLOEXEC);
    if (s_chip < 0) { perror("open " GPIO_CHIP); return -1; }

    if (GPIO_SHIELD_POWER >= 0) {
        struct gpiohandle_request req = { 0 };
        req.lineoffsets[0] = GPIO_SHIELD_POWER;
        req.lines = 1;
        req.flags = GPIOHANDLE_REQUEST_OUTPUT;
        req.default_values[0] = 1;
        strcpy(req.consumer_label, "shield-power");
        if (ioctl(s_chip, GPIO_GET_LINEHANDLE_IOCTL, &req) < 0) {
            perror("shield power GPIO");
            return -1;
        }
        s_power_fd = req.fd;
        usleep(10000);          /* let the shield's pull-ups settle */
    }
    return 0;
}

void buttons_close(void)
{
    if (s_poll_fd >= 0) close(s_poll_fd);
    if (s_power_fd >= 0) close(s_power_fd);
    if (s_chip >= 0) close(s_chip);
    s_poll_fd = s_power_fd = s_chip = -1;
}

int buttons_poll_init(void)
{
    struct gpiohandle_request req = { 0 };
    for (int b = 0; b < BTN_COUNT; b++) req.lineoffsets[b] = s_gpio[b];
    req.lines = BTN_COUNT;
    req.flags = GPIOHANDLE_REQUEST_INPUT;
    strcpy(req.consumer_label, "whack-poll");
    if (ioctl(s_chip, GPIO_GET_LINEHANDLE_IOCTL, &req) < 0) {
        perror("buttons_poll_init");
        return -1;
    }
    s_poll_fd = req.fd;
    return 0;
}

int buttons_poll(bool pressed[BTN_COUNT])
{
    struct gpiohandle_data data;
    if (ioctl(s_poll_fd, GPIOHANDLE_GET_LINE_VALUES_IOCTL, &data) < 0) return -1;
    for (int b = 0; b < BTN_COUNT; b++) pressed[b] = data.values[b] == 0;   /* active low */
    return 0;
}

int button_event_open(int button)
{
    struct gpioevent_request req = { 0 };
    req.lineoffset = s_gpio[button];
    req.handleflags = GPIOHANDLE_REQUEST_INPUT;
    req.eventflags = GPIOEVENT_REQUEST_BOTH_EDGES;
    snprintf(req.consumer_label, sizeof req.consumer_label, "whack-%s", button_name(button));
    if (ioctl(s_chip, GPIO_GET_LINEEVENT_IOCTL, &req) < 0) {
        perror("button_event_open");
        return -1;
    }
    return req.fd;
}

int button_event_read(int fd, int button, button_event_t *ev)
{
    struct gpioevent_data d;
    ssize_t n;
    do n = read(fd, &d, sizeof d); while (n < 0 && errno == EINTR);
    if (n != (ssize_t)sizeof d) return -1;
    ev->button = button;
    ev->pressed = d.id == GPIOEVENT_EVENT_FALLING_EDGE;    /* active low */
    ev->t_ns = d.timestamp;
    return 0;
}

const char *button_name(int button)
{
    static const char *names[BTN_COUNT] = { "A", "B", "C", "D", "E", "F" };
    return (button >= 0 && button < BTN_COUNT) ? names[button] : "?";
}
