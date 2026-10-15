#include "game.h"

/* Starts a rate counter at the current game time, with the first take rounded to the nearest unit. */
void RateCounter_Start(RateCounter *rc, s32 rate)
{
    rc->accum = RATE_ACCUM_START;
    rc->last_time = g_gameTime;
    rc->rate = rate;
}
