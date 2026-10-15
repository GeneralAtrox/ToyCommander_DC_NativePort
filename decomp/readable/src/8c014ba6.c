#include "game.h"

/* Adds the 1/1000 units earned since the last update (rate per 1000 ticks of g_gameTime), then
 * hands the meter to MeterAnim_TakeWhole. Returns 0 when the meter is stopped and nothing elapsed. */
s32 MeterAnim_Take(MeterAnim *m)
{
    u32 elapsed = g_gameTime - m->last_time;

    if (elapsed == 0 && m->rate == 0) {
        return 0;
    }

    m->accum = (s32)((u32)m->accum + elapsed * (u32)m->rate);
    m->last_time = g_gameTime;

    return MeterAnim_TakeWhole(m);
}
