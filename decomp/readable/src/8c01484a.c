#include "game.h"

/* Clamps value into [ramp->min, ramp->max], stores it as the current value and
   retargets the ramp. Does nothing when the value is unchanged. */
void Ramp_SetValue(RampedValue *ramp, s32 ticks, f32 value)
{
    f32 clamped;

    if (value == ramp->value) {
        return;
    }
    if (value > ramp->max) {
        clamped = ramp->max;
    } else if (ramp->min > value) {
        clamped = ramp->min;
    } else {
        clamped = value;
    }
    ramp->value = clamped;
    /* The target argument is always 0.0f: the raw call passes a zeroed float argument block. */
    Ramp_SetTarget(ramp, ticks, 0.0f);
}
