#include "fb.h"

#include <ctype.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <linux/kd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

static int s_fd = -1;
static uint8_t *s_screen;          /* the mapped framebuffer, NULL in memory mode */
static size_t s_screen_len;
static struct fb_var_screeninfo s_var;
static struct fb_fix_screeninfo s_fix;
static color_t *s_back;            /* back buffer, RGB565 */
static int s_w, s_h;
static int s_tty = -1;            /* the console, switched to graphics mode while we draw */

int fb_open_memory(int width, int height)
{
    s_w = width;
    s_h = height;
    s_back = calloc((size_t)s_w * s_h, sizeof(color_t));
    return s_back ? 0 : -1;
}

int fb_open(const char *device)
{
    s_fd = open(device, O_RDWR | O_CLOEXEC);
    if (s_fd < 0) { perror(device); return -1; }
    if (ioctl(s_fd, FBIOGET_VSCREENINFO, &s_var) < 0 || ioctl(s_fd, FBIOGET_FSCREENINFO, &s_fix) < 0) {
        perror("framebuffer info");
        return -1;
    }
    if (s_var.bits_per_pixel != 16 && s_var.bits_per_pixel != 32) {
        fprintf(stderr, "%s: %u bits per pixel not supported\n", device, s_var.bits_per_pixel);
        return -1;
    }
    s_screen_len = s_fix.smem_len;
    s_screen = mmap(NULL, s_screen_len, PROT_READ | PROT_WRITE, MAP_SHARED, s_fd, 0);
    if (s_screen == MAP_FAILED) { perror("mmap framebuffer"); s_screen = NULL; return -1; }
    printf("%s: %ux%u, %u bpp\n", device, s_var.xres, s_var.yres, s_var.bits_per_pixel);

    /* stop the text console (and its blinking cursor) from drawing over the game; needs root */
    s_tty = open("/dev/tty0", O_RDWR | O_CLOEXEC);
    if (s_tty >= 0 && ioctl(s_tty, KDSETMODE, KD_GRAPHICS) < 0) { close(s_tty); s_tty = -1; }
    return fb_open_memory((int)s_var.xres, (int)s_var.yres);
}

void fb_close(void)
{
    if (s_tty >= 0) { ioctl(s_tty, KDSETMODE, KD_TEXT); close(s_tty); s_tty = -1; }
    if (s_screen) munmap(s_screen, s_screen_len);
    if (s_fd >= 0) close(s_fd);
    free(s_back);
    s_screen = NULL;
    s_back = NULL;
    s_fd = -1;
}

int fb_width(void)  { return s_w; }
int fb_height(void) { return s_h; }

static inline uint32_t pack(color_t c)
{
    const uint32_t r = (c >> 11) & 0x1F, g = (c >> 5) & 0x3F, b = c & 0x1F;
    return (r >> (5 - s_var.red.length)   << s_var.red.offset)   |
           (g >> (6 - s_var.green.length) << s_var.green.offset) |
           (b >> (5 - s_var.blue.length)  << s_var.blue.offset);
}

void fb_present(void)
{
    if (!s_screen) return;
    const int standard565 = s_var.bits_per_pixel == 16 && s_var.red.offset == 11 &&
                            s_var.green.offset == 5 && s_var.blue.offset == 0;
    for (int y = 0; y < s_h; y++) {
        uint8_t *row = s_screen + (size_t)(y + s_var.yoffset) * s_fix.line_length;
        const color_t *src = s_back + (size_t)y * s_w;
        if (standard565) {
            memcpy(row, src, (size_t)s_w * 2);
        } else if (s_var.bits_per_pixel == 16) {
            uint16_t *dst = (uint16_t *)row;
            for (int x = 0; x < s_w; x++) dst[x] = (uint16_t)pack(src[x]);
        } else {
            /* 32 bpp: expand 5/6 bit channels to 8 bits */
            uint32_t *dst = (uint32_t *)row;
            for (int x = 0; x < s_w; x++) {
                const uint32_t c = src[x];
                const uint32_t r = ((c >> 11) & 0x1F) * 255 / 31;
                const uint32_t g = ((c >> 5) & 0x3F) * 255 / 63;
                const uint32_t b = (c & 0x1F) * 255 / 31;
                dst[x] = r << s_var.red.offset | g << s_var.green.offset | b << s_var.blue.offset;
            }
        }
    }
}

int fb_save_ppm(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    fprintf(f, "P6\n%d %d\n255\n", s_w, s_h);
    for (int i = 0; i < s_w * s_h; i++) {
        const color_t c = s_back[i];
        const uint8_t px[3] = { (uint8_t)(((c >> 11) & 0x1F) * 255 / 31),
                                (uint8_t)(((c >> 5) & 0x3F) * 255 / 63),
                                (uint8_t)((c & 0x1F) * 255 / 31) };
        fwrite(px, 1, 3, f);
    }
    fclose(f);
    return 0;
}

/* -------------------------------------------------------------------------- */

void gfx_clear(color_t c)
{
    for (int i = 0; i < s_w * s_h; i++) s_back[i] = c;
}

void gfx_rect(int x, int y, int w, int h, color_t c)
{
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
    int x1 = x + w > s_w ? s_w : x + w, y1 = y + h > s_h ? s_h : y + h;
    for (int yy = y0; yy < y1; yy++)
        for (int xx = x0; xx < x1; xx++) s_back[yy * s_w + xx] = c;
}

void gfx_ellipse(int cx, int cy, int rx, int ry, color_t c)
{
    for (int dy = -ry; dy <= ry; dy++) {
        const int y = cy + dy;
        if (y < 0 || y >= s_h) continue;
        for (int dx = -rx; dx <= rx; dx++) {
            const int x = cx + dx;
            if (x < 0 || x >= s_w) continue;
            if ((long)dx * dx * ry * ry + (long)dy * dy * rx * rx <= (long)rx * rx * ry * ry)
                s_back[y * s_w + x] = c;
        }
    }
}

void gfx_circle(int cx, int cy, int r, color_t c)
{
    gfx_ellipse(cx, cy, r, r, c);
}

static const struct { char c; uint8_t col[5]; } FONT[] = {
    {' ',{0x00,0x00,0x00,0x00,0x00}}, {'-',{0x08,0x08,0x08,0x08,0x08}},
    {'.',{0x00,0x60,0x60,0x00,0x00}}, {':',{0x00,0x36,0x36,0x00,0x00}},
    {'!',{0x00,0x00,0x5F,0x00,0x00}}, {'/',{0x20,0x10,0x08,0x04,0x02}},
    {'+',{0x08,0x08,0x3E,0x08,0x08}},
    {'0',{0x3E,0x51,0x49,0x45,0x3E}}, {'1',{0x00,0x42,0x7F,0x40,0x00}},
    {'2',{0x42,0x61,0x51,0x49,0x46}}, {'3',{0x21,0x41,0x45,0x4B,0x31}},
    {'4',{0x18,0x14,0x12,0x7F,0x10}}, {'5',{0x27,0x45,0x45,0x45,0x39}},
    {'6',{0x3C,0x4A,0x49,0x49,0x30}}, {'7',{0x01,0x71,0x09,0x05,0x03}},
    {'8',{0x36,0x49,0x49,0x49,0x36}}, {'9',{0x06,0x49,0x49,0x29,0x1E}},
    {'A',{0x7E,0x11,0x11,0x11,0x7E}}, {'B',{0x7F,0x49,0x49,0x49,0x36}},
    {'C',{0x3E,0x41,0x41,0x41,0x22}}, {'D',{0x7F,0x41,0x41,0x22,0x1C}},
    {'E',{0x7F,0x49,0x49,0x49,0x41}}, {'F',{0x7F,0x09,0x09,0x09,0x01}},
    {'G',{0x3E,0x41,0x49,0x49,0x7A}}, {'H',{0x7F,0x08,0x08,0x08,0x7F}},
    {'I',{0x00,0x41,0x7F,0x41,0x00}}, {'J',{0x20,0x40,0x41,0x3F,0x01}},
    {'K',{0x7F,0x08,0x14,0x22,0x41}}, {'L',{0x7F,0x40,0x40,0x40,0x40}},
    {'M',{0x7F,0x02,0x0C,0x02,0x7F}}, {'N',{0x7F,0x04,0x08,0x10,0x7F}},
    {'O',{0x3E,0x41,0x41,0x41,0x3E}}, {'P',{0x7F,0x09,0x09,0x09,0x06}},
    {'Q',{0x3E,0x41,0x51,0x21,0x5E}}, {'R',{0x7F,0x09,0x19,0x29,0x46}},
    {'S',{0x46,0x49,0x49,0x49,0x31}}, {'T',{0x01,0x01,0x7F,0x01,0x01}},
    {'U',{0x3F,0x40,0x40,0x40,0x3F}}, {'V',{0x1F,0x20,0x40,0x20,0x1F}},
    {'W',{0x3F,0x40,0x38,0x40,0x3F}}, {'X',{0x63,0x14,0x08,0x14,0x63}},
    {'Y',{0x07,0x08,0x70,0x08,0x07}}, {'Z',{0x61,0x51,0x49,0x45,0x43}},
};

void gfx_text(int x, int y, const char *s, int scale, color_t c)
{
    for (; *s; s++, x += 6 * scale) {
        const char ch = (char)toupper((unsigned char)*s);
        const uint8_t *g = NULL;
        for (size_t i = 0; i < sizeof FONT / sizeof FONT[0]; i++)
            if (FONT[i].c == ch) { g = FONT[i].col; break; }
        if (!g) continue;
        for (int col = 0; col < 5; col++)
            for (int row = 0; row < 7; row++)
                if (g[col] >> row & 1) gfx_rect(x + col * scale, y + row * scale, scale, scale, c);
    }
}

int gfx_text_width(const char *s, int scale)
{
    const int n = (int)strlen(s);
    return n ? n * 6 * scale - scale : 0;
}

void gfx_text_centered(int cx, int y, const char *s, int scale, color_t c)
{
    gfx_text(cx - gfx_text_width(s, scale) / 2, y, s, scale, c);
}
