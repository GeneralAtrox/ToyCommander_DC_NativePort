#include "game.h"

/* Advances ramp->value towards ramp->target by rate per tick elapsed since ramp->start_time, without passing the target. */
f32 Ramp_Update(RampedValue *ramp)
{
    u32 now;
    s32 elapsed;

    if (ramp->target == ramp->value) {
        return ramp->value;
    }

    now = g_gameTime;
    elapsed = (s32)(now - ramp->start_time);
    if (elapsed == 0) {
        return ramp->value;
    }

    ramp->start_time = now;
    ramp->value = ramp->rate * (f32)elapsed + ramp->value;

    if (ramp->rate > 0.0f) {
        if (ramp->value > ramp->target) {
            ramp->value = ramp->target;
        }
    } else {
        if (ramp->target > ramp->value) {
            ramp->value = ramp->target;
        }
    }

    return ramp->value;
}
