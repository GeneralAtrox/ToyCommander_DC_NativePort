#include "game.h"

/* Sets the rate of a rate counter. First folds the time elapsed at the old rate into accum,
 * then stores the new rate and stamps the current time. */
void RateCounter_SetRate(RateCounter *rc, s32 rate)
{
    u32 now = g_gameTime;
    u32 elapsed = now - rc->last_time;

    rc->accum = (s32)((u32)rc->accum + elapsed * (u32)rate);
    rc->rate = rate;
    rc->last_time = now;
}
