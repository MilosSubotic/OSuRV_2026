#include "game.h"

#include <stdlib.h>
#include "config.h"

#define MS 1000000ULL

void game_init(game_t *g)
{
    const int high = g->high_score;
    *g = (game_t){ 0 };
    g->state = GAME_IDLE;
    g->mole = g->last_mole = g->flash_hole = -1;
    g->high_score = high;
    g->seed = 12345;
}

void game_start(game_t *g, uint64_t now_ns)
{
    const unsigned seed = g->seed ^ (unsigned)now_ns;
    game_init(g);
    g->seed = seed;
    g->state = GAME_PLAYING;
    g->start_ns = now_ns;
    g->end_ns = now_ns + GAME_SECONDS * 1000 * MS;
    g->next_mole_ns = now_ns + 1000 * MS;
}

static uint64_t up_time_ns(const game_t *g, uint64_t now_ns)
{
    /* moles get faster during the game */
    const uint64_t total = g->end_ns - g->start_ns, done = now_ns - g->start_ns;
    const uint64_t ms = MOLE_UP_START_MS - (MOLE_UP_START_MS - MOLE_UP_END_MS) * done / total;
    return ms * MS;
}

void game_tick(game_t *g, uint64_t now_ns)
{
    if (g->state != GAME_PLAYING) return;

    if (now_ns >= g->end_ns) {
        g->state = GAME_OVER;
        g->mole = -1;
        if (g->score > g->high_score) g->high_score = g->score;
        return;
    }
    if (g->mole >= 0 && now_ns >= g->mole_down_ns) {          /* it got away */
        g->escaped++;
        g->last_mole = g->mole;
        g->last_up_ns = g->mole_up_ns;
        g->last_down_ns = g->mole_down_ns;
        g->mole = -1;
        g->next_mole_ns = now_ns +
            (MOLE_GAP_MIN_MS + rand_r(&g->seed) % (MOLE_GAP_MAX_MS - MOLE_GAP_MIN_MS + 1)) * MS;
    }
    if (g->mole < 0 && now_ns >= g->next_mole_ns) {           /* a new one */
        int h;
        do h = rand_r(&g->seed) % HOLES; while (h == g->last_mole);
        g->mole = h;
        g->mole_up_ns = now_ns;
        g->mole_down_ns = now_ns + up_time_ns(g, now_ns);
    }
}

static void hit(game_t *g, int hole, uint64_t up_ns, uint64_t t_press_ns)
{
    const int ms = (int)((t_press_ns - up_ns) / MS);
    g->hits++;
    g->last_ms = ms;
    if (g->best_ms == 0 || ms < g->best_ms) g->best_ms = ms;
    g->sum_ms += ms;
    const int bonus = ms < MOLE_UP_START_MS ? (MOLE_UP_START_MS - ms) / 100 : 0;
    g->score += SCORE_HIT + bonus;
    g->flash_hole = hole;
    g->flash_hit = true;
}

void game_press(game_t *g, int hole, uint64_t t_press_ns)
{
    if (g->state != GAME_PLAYING || hole < 0 || hole >= HOLES) return;
    g->flash_until_ns = t_press_ns + FLASH_MS * MS;

    if (g->mole == hole && t_press_ns >= g->mole_up_ns) {
        hit(g, hole, g->mole_up_ns, t_press_ns);
        g->last_mole = g->mole;
        g->mole = -1;
        g->next_mole_ns = t_press_ns +
            (MOLE_GAP_MIN_MS + rand_r(&g->seed) % (MOLE_GAP_MAX_MS - MOLE_GAP_MIN_MS + 1)) * MS;
        return;
    }
    /* pressed while the previous mole was still up, but processed after it went down */
    if (g->mole < 0 && g->last_mole == hole && g->last_up_ns &&
        t_press_ns >= g->last_up_ns && t_press_ns < g->last_down_ns) {
        g->escaped--;
        hit(g, hole, g->last_up_ns, t_press_ns);
        g->last_up_ns = 0;
        return;
    }
    g->wrong++;
    g->score = g->score > SCORE_WRONG ? g->score - SCORE_WRONG : 0;
    g->flash_hole = hole;
    g->flash_hit = false;
}

int game_seconds_left(const game_t *g, uint64_t now_ns)
{
    if (g->state == GAME_IDLE) return GAME_SECONDS;
    if (g->state == GAME_OVER || now_ns >= g->end_ns) return 0;
    return (int)((g->end_ns - now_ns + 999 * MS) / (1000 * MS));
}

int game_avg_ms(const game_t *g)
{
    return g->hits ? (int)(g->sum_ms / g->hits) : 0;
}
