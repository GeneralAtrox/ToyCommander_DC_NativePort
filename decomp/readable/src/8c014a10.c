#include "game.h"

/* Adds the rate's growth since the last take to accum, then returns the whole units taken from it.
 * Does nothing (returns 0) when the rate is zero and no time has passed. */
s32 RateCounter_Take(RateCounter *rc)
{
    u32 now = g_gameTime;
    u32 elapsed = now - rc->last_time;

    if (rc->rate == 0 && elapsed == 0) {
        return 0;
    }
    rc->accum = (s32)((u32)rc->accum + (u32)rc->rate * elapsed);
    rc->last_time = now;
    return RateCounter_TakeWhole(rc);
}
