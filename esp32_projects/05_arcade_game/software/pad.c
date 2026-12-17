#include "pad.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

static int  s_fd = -1;
static char s_line[64];
static int  s_len;
static bool s_down[BTN_COUNT];
static int  s_x = 512, s_y = 512;

static uint64_t now_ns(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000ULL + (uint64_t)t.tv_nsec;
}

/* Reads bytes until one whole line is in s_line. 1 = line ready, 0 = nothing more now, -1 = error */
static int read_line(int timeout_ms)
{
    for (;;) {
        char c;
        const ssize_t n = read(s_fd, &c, 1);
        if (n == 1) {
            if (c == '\r') continue;
            if (c == '\n') { s_line[s_len] = 0; s_len = 0; return 1; }
            if (s_len < (int)sizeof s_line - 1) s_line[s_len++] = c;
            continue;
        }
        if (n == 0) return -1;                                  /* unplugged */
        if (errno == EINTR) continue;
        if (errno != EAGAIN) return -1;
        if (timeout_ms == 0) return 0;
        struct pollfd p = { .fd = s_fd, .events = POLLIN };
        const int r = poll(&p, 1, timeout_ms);
        if (r == 0) return 0;
        if (r < 0 && errno != EINTR) return -1;
    }
}

static int button_index(char c)
{
    static const char names[BTN_COUNT] = { 'A', 'B', 'C', 'D', 'E', 'F', 'K' };
    for (int b = 0; b < BTN_COUNT; b++) if (names[b] == c) return b;
    return -1;
}

/* Parses s_line. 1 = event, 0 = some other line */
static int parse(pad_event_t *ev, uint64_t t_rx_ns)
{
    char name;
    int pressed, x, y;
    unsigned long t;
    ev->t_rx_ns = t_rx_ns;
    if (sscanf(s_line, "B %c %d %lu", &name, &pressed, &t) == 3 && button_index(name) >= 0) {
        ev->type = PAD_BUTTON;
        ev->button = button_index(name);
        ev->pressed = pressed != 0;
        ev->t_us = (uint32_t)t;
        s_down[ev->button] = ev->pressed;
        return 1;
    }
    if (sscanf(s_line, "J %d %d %lu", &x, &y, &t) == 3) {
        ev->type = PAD_JOYSTICK;
        ev->x = s_x = x;
        ev->y = s_y = y;
        ev->t_us = (uint32_t)t;
        return 1;
    }
    return 0;
}

int pad_open(const char *device)
{
    s_fd = open(device, O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC);
    if (s_fd < 0) { perror(device); return -1; }

    struct termios tio;
    if (tcgetattr(s_fd, &tio) < 0) { perror("tcgetattr"); return -1; }
    cfmakeraw(&tio);
    cfsetispeed(&tio, B115200);
    cfsetospeed(&tio, B115200);
    tio.c_cflag |= CLOCAL | CREAD;
    if (tcsetattr(s_fd, TCSANOW, &tio) < 0) { perror("tcsetattr"); return -1; }

    /* opening the port restarts the Arduino; wait for its greeting */
    const uint64_t give_up = now_ns() + 3000000000ULL;
    while (now_ns() < give_up) {
        if (read_line(100) == 1 && strncmp(s_line, "HELLO", 5) == 0) {
            printf("%s: %s\n", device, s_line);
            return 0;
        }
    }
    fprintf(stderr, "%s: no greeting from the Arduino, is whack_pad.ino uploaded? Going on anyway.\n",
            device);
    return 0;
}

void pad_close(void)
{
    if (s_fd >= 0) close(s_fd);
    s_fd = -1;
}

int pad_fd(void)
{
    return s_fd;
}

int pad_poll(bool pressed[BTN_COUNT])
{
    pad_event_t ev;
    int r;
    while ((r = read_line(0)) == 1) parse(&ev, now_ns());
    if (r < 0) return -1;
    memcpy(pressed, s_down, sizeof s_down);
    return 0;
}

int pad_read(pad_event_t *ev)
{
    for (;;) {
        const int r = read_line(-1);
        if (r < 0) return -1;
        if (r == 1 && parse(ev, now_ns())) return 0;
    }
}

void pad_joystick(int *x, int *y)
{
    *x = s_x;
    *y = s_y;
}

const char *button_name(int button)
{
    static const char *names[BTN_COUNT] = { "A", "B", "C", "D", "E", "F", "K" };
    return (button >= 0 && button < BTN_COUNT) ? names[button] : "?";
}
