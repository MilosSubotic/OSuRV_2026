#include "pad.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#include "config.h"

static int  s_fd = -1;
static bool s_latched[PAD_COUNT];

static int key_to_button(int code)
{
    switch (code) {
    case KEY_Z:     return PAD_A;
    case KEY_X:     return PAD_B;
    case KEY_A:     return PAD_C;
    case KEY_S:     return PAD_D;
    case KEY_Q:     return PAD_E;
    case KEY_W:     return PAD_F;
    case KEY_ENTER: return PAD_K;
    case KEY_UP:    return PAD_UP;
    case KEY_DOWN:  return PAD_DOWN;
    case KEY_LEFT:  return PAD_LEFT;
    case KEY_RIGHT: return PAD_RIGHT;
    default:        return -1;
    }
}

static int find_by_name(char *path, size_t len)
{
    DIR *d = opendir("/dev/input");
    if (!d) return -1;
    struct dirent *e;
    int found = -1;
    while (found < 0 && (e = readdir(d))) {
        if (strncmp(e->d_name, "event", 5) != 0) continue;
        snprintf(path, len, "/dev/input/%s", e->d_name);
        const int fd = open(path, O_RDONLY | O_CLOEXEC);
        if (fd < 0) continue;
        char name[128] = "";
        ioctl(fd, EVIOCGNAME(sizeof name), name);
        close(fd);
        if (strcmp(name, PAD_NAME) == 0) found = 0;
    }
    closedir(d);
    return found;
}

int pad_open(const char *device)
{
    char path[300];
    if (!device) {
        if (find_by_name(path, sizeof path) < 0) {
            fprintf(stderr, "\"%s\" not found. Is ardino_kontroler.py running? "
                    "(or give the device: ./whack /dev/fb0 /dev/input/eventN)\n", PAD_NAME);
            return -1;
        }
        device = path;
    }
    s_fd = open(device, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (s_fd < 0) { perror(device); return -1; }

    char name[128] = "?";
    ioctl(s_fd, EVIOCGNAME(sizeof name), name);
    printf("%s: %s\n", device, name);

    int clock = CLOCK_MONOTONIC;                 /* timestamps on the same clock as clock_gettime */
    if (ioctl(s_fd, EVIOCSCLOCKID, &clock) < 0) perror("EVIOCSCLOCKID");
    if (ioctl(s_fd, EVIOCGRAB, 1) < 0) perror("EVIOCGRAB");    /* keep the keys away from the console */
    return 0;
}

void pad_close(void)
{
    if (s_fd >= 0) close(s_fd);              /* also releases the grab */
    s_fd = -1;
}

int pad_fd(void)
{
    return s_fd;
}

/* 1 = event, 0 = nothing now, -1 = error */
static int next_event(pad_event_t *ev, int timeout_ms)
{
    for (;;) {
        struct input_event ie;
        const ssize_t n = read(s_fd, &ie, sizeof ie);
        if (n == (ssize_t)sizeof ie) {
            if (ie.type != EV_KEY || ie.value == 2) continue;           /* 2 = auto-repeat */
            const int b = key_to_button(ie.code);
            if (b < 0) continue;
            ev->button = b;
            ev->pressed = ie.value == 1;
            ev->t_ns = (uint64_t)ie.input_event_sec * 1000000000ULL +
                       (uint64_t)ie.input_event_usec * 1000ULL;
            return 1;
        }
        if (n < 0 && errno == EINTR) continue;
        if (n < 0 && errno != EAGAIN) return -1;
        if (n >= 0 && n != (ssize_t)sizeof ie) return -1;
        if (timeout_ms == 0) return 0;
        struct pollfd p = { .fd = s_fd, .events = POLLIN };
        if (poll(&p, 1, timeout_ms) < 0 && errno != EINTR) return -1;
    }
}

int pad_poll(bool pressed_since_last[PAD_COUNT])
{
    pad_event_t ev;
    int r;
    while ((r = next_event(&ev, 0)) == 1)
        if (ev.pressed) s_latched[ev.button] = true;
    if (r < 0) return -1;
    memcpy(pressed_since_last, s_latched, sizeof s_latched);
    memset(s_latched, 0, sizeof s_latched);
    return 0;
}

int pad_read(pad_event_t *ev)
{
    return next_event(ev, -1) == 1 ? 0 : -1;
}

const char *button_name(int button)
{
    static const char *names[PAD_COUNT] = { "A", "B", "C", "D", "E", "F", "K",
                                            "UP", "DOWN", "LEFT", "RIGHT" };
    return (button >= 0 && button < PAD_COUNT) ? names[button] : "?";
}
