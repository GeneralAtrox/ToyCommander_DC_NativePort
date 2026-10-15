#include "game.h"

/* Sets a new rate on the meter. The units gained at the old rate since the last
 * update are banked into accum first, then the clock marks the new start. */
void MeterAnim_SetRate(MeterAnim *m, s32 rate)
{
    u32 now = g_gameTime;
    u32 elapsed = now - m->last_time;

    m->rate = rate;
    m->accum = (s32)((u32)m->accum + elapsed * (u32)m->rate);
    m->last_time = now;
}
