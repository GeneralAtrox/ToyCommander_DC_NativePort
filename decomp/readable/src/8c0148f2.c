#include "game.h"

/* Starts a ramp towards its target over duration ticks, from the current game time. The rate is
 * negative when the value is above the target, so the ramp moves down. */
void Ramp_Start(RampedValue *ramp, s32 duration)
{
    f32 rate = 1.0f / (f32)duration;

    ramp->start_time = g_gameTime;
    ramp->duration = duration;
    ramp->rate = rate;
    if (ramp->value > ramp->target) {
        ramp->rate = -ramp->rate;
    }
}
