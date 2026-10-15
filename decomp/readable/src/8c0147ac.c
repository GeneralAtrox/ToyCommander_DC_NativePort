#include "game.h"

/* Clamps v into the ramp's [min, max] range. */
static f32 Ramp_Clamp(const RampedValue *ramp, f32 v)
{
    if (v > ramp->max) {
        return ramp->max;
    }
    if (ramp->min > v) {
        return ramp->min;
    }
    return v;
}

/* Starts a ramp towards target over ticks game ticks. Does nothing when the ramp already
 * has this target and duration. The value is pulled to zero when it lies on the other side
 * of zero from the target, and the rate is signed so that value moves towards target. */
void Ramp_SetTarget(RampedValue *ramp, s32 ticks, f32 target)
{
    f32 clamped = Ramp_Clamp(ramp, target);

    if (clamped == ramp->target && ticks == ramp->duration) {
        return;
    }

    ramp->start_time = g_gameTime;
    ramp->target = Ramp_Clamp(ramp, clamped);

    if (ramp->target != 0.0f) {
        if (ramp->value < 0.0f) {
            if (!(ramp->target < 0.0f)) {
                ramp->value = 0.0f;
            }
        } else if (ramp->target < 0.0f) {
            ramp->value = 0.0f;
        }
    }

    ramp->duration = ticks;
    ramp->rate = 1.0f / (f32)ticks;
    if (ramp->value > ramp->target) {
        ramp->rate = -ramp->rate;
    }
}
