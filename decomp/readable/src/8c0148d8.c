#include "game.h"

/* Sets both limits of a ramped value: the minimum first, then the maximum. */
void Ramp_SetLimits(RampedValue *ramp, f32 min, f32 max)
{
    Ramp_SetMin(ramp, min);
    Ramp_SetMax(ramp, max);
}
