#include "draw.h"

#include <stdio.h>
#include "config.h"
#include "fb.h"

#define GRASS      RGB(46, 125, 50)
#define GRASS_DARK RGB(34, 96, 38)
#define HOLE       RGB(40, 26, 16)
#define MOLE       RGB(121, 85, 58)
#define MOLE_LIGHT RGB(188, 150, 118)
#define BOARD      RGB(18, 22, 38)
#define WHITE      RGB(255, 255, 255)
#define GREY       RGB(150, 155, 170)
#define YELLOW     RGB(255, 214, 0)
#define RED        RGB(229, 57, 53)
#define BLACK      RGB(0, 0, 0)

static void hole_pos(int hole, int *x, int *y)
{
    /* the same diamond as the four big buttons on the shield: A top, B right, C bottom, D left */
    const int cx = fb_width() / 4, cy = fb_height() / 2 + 8;
    const int d = (fb_width() / 2 < fb_height() ? fb_width() / 2 : fb_height()) * 30 / 100;
    static const int dx[4] = { 0, 1, 0, -1 }, dy[4] = { -1, 0, 1, 0 };
    *x = cx + dx[hole] * d;
    *y = cy + dy[hole] * d;
}

static void draw_mole(int x, int y)
{
    gfx_circle(x, y - 10, 22, MOLE);
    gfx_ellipse(x, y - 2, 12, 8, MOLE_LIGHT);
    gfx_circle(x - 8, y - 18, 3, BLACK);
    gfx_circle(x + 8, y - 18, 3, BLACK);
    gfx_ellipse(x, y - 6, 5, 3, RGB(240, 120, 140));
}

static void draw_game(const game_t *g, uint64_t now_ns)
{
    const int w = fb_width() / 2, h = fb_height();
    gfx_rect(0, 0, w, h, GRASS);
    for (int i = 0; i < 12; i++) gfx_rect((i * 53) % w, (i * 97) % h, 3, 6, GRASS_DARK);
    gfx_text_centered(w / 2, 8, "WHACK-A-MOLE", 2, WHITE);

    static const char *labels[4] = { "A", "B", "C", "D" };
    for (int i = 0; i < HOLES; i++) {
        int x, y;
        hole_pos(i, &x, &y);
        const int flashing = g->flash_hole == i && now_ns < g->flash_until_ns;
        if (flashing) gfx_ellipse(x, y + 8, 36, 17, g->flash_hit ? YELLOW : RED);
        gfx_ellipse(x, y + 8, 32, 13, HOLE);
        if (g->mole == i) draw_mole(x, y);
        gfx_text_centered(x, y + 26, labels[i], 1, WHITE);
        if (flashing && g->flash_hit) gfx_text_centered(x, y - 46, "HIT!", 2, YELLOW);
    }

    if (g->state == GAME_IDLE) {
        gfx_rect(10, h - 34, w - 20, 26, BLACK);
        gfx_text_centered(w / 2, h - 28, "PRESS E TO START", 2, YELLOW);
    } else if (g->state == GAME_OVER) {
        gfx_rect(10, h - 34, w - 20, 26, BLACK);
        gfx_text_centered(w / 2, h - 28, "GAME OVER - E", 2, YELLOW);
    }
}

static void row(int x, int y, const char *label, const char *value, color_t c)
{
    gfx_text(x, y, label, 2, GREY);
    gfx_text(x + 108, y, value, 2, c);
}

static void draw_board(const game_t *g, uint64_t now_ns, const char *info)
{
    const int x0 = fb_width() / 2, w = fb_width() - x0, h = fb_height();
    char s[32];
    gfx_rect(x0, 0, w, h, BOARD);
    gfx_rect(x0, 0, 2, h, WHITE);

    const int x = x0 + 14;
    gfx_text(x, 10, "SCORE", 2, GREY);
    snprintf(s, sizeof s, "%d", g->score);
    gfx_text(x, 30, s, 4, YELLOW);
    snprintf(s, sizeof s, "%2d", game_seconds_left(g, now_ns));
    gfx_text(x0 + w - 14 - gfx_text_width(s, 4), 30, s, 4, WHITE);
    gfx_text(x0 + w - 14 - gfx_text_width("TIME", 2), 10, "TIME", 2, GREY);

    int y = 78;
    snprintf(s, sizeof s, "%d", g->hits);    row(x, y, "HITS", s, WHITE);     y += 22;
    snprintf(s, sizeof s, "%d", g->escaped); row(x, y, "MISSED", s, WHITE);   y += 22;
    snprintf(s, sizeof s, "%d", g->wrong);   row(x, y, "WRONG", s, WHITE);    y += 30;

    gfx_text(x, y, "REACTION MS", 2, GREY);                                   y += 22;
    snprintf(s, sizeof s, "%d", g->last_ms);       row(x, y, "LAST", s, WHITE); y += 22;
    snprintf(s, sizeof s, "%d", g->best_ms);       row(x, y, "BEST", s, WHITE); y += 22;
    snprintf(s, sizeof s, "%d", game_avg_ms(g));   row(x, y, "AVG", s, WHITE);  y += 30;

    snprintf(s, sizeof s, "%d", g->high_score);    row(x, y, "HIGH", s, YELLOW);

    if (info) gfx_text(x, h - 18, info, 1, GREY);
}

void draw_frame(const game_t *g, uint64_t now_ns, const char *info)
{
    draw_game(g, now_ns);
    draw_board(g, now_ns, info);
}
