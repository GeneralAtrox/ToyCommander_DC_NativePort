#include "game.h"

/* Sets the ramp's limits to -RAMP_LIMIT..RAMP_LIMIT, then resets it. */
void Ramp_Init(RampedValue *ramp)
{
    ramp->min = -RAMP_LIMIT;
    ramp->max = RAMP_LIMIT;
    Ramp_Reset(ramp);
}
