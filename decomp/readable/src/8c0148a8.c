#include "game.h"

/* Sets the lower limit of a ramp, clamped to -RAMP_LIMIT. Value and target are raised to the new limit
 * if they are below it, and the ramp restarts from the current game time. */
void Ramp_SetMin(RampedValue *ramp, f32 min)
{
    if (ramp->min == min) {
        return;
    }
    if (min < -RAMP_LIMIT) {
        min = -RAMP_LIMIT;
    }
    ramp->min = min;
    if (min > ramp->value) {
        ramp->value = min;
    }
    if (min > ramp->target) {
        ramp->target = min;
    }
    ramp->start_time = g_gameTime;
}
