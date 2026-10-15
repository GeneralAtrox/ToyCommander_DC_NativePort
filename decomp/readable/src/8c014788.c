#include "game.h"

/* Zeroes the ramp's current value, target and rate, and clears its duration and start time. */
void Ramp_Reset(RampedValue *ramp)
{
    ramp->value = 0.0f;
    ramp->target = 0.0f;
    ramp->rate = 0.0f;
    ramp->duration = 0;
    ramp->start_time = 0;
}
