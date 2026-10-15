#include "game.h"

/* Starts a fuel or health meter animation: 500 ticks from one value to another, from the current game time.
 * The rate is kept when the value rises, negated when it falls, and 0 when value equals target. */
void MeterAnim_Start(MeterAnim *meter, s32 rate, s32 value, s32 target)
{
    s32 step = rate;

    if (value == target) {
        step = 0;
    } else if (value > target) {
        step = (s32)(0u - (u32)rate);
    }
    meter->accum = 500;
    meter->last_time = g_gameTime;
    meter->rate = step;
    meter->value = value;
    meter->target = target;
}
