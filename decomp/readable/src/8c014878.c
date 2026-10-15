#include "game.h"

/* Sets the upper limit of a ramped value, clamped to RAMP_LIMIT. A value or target above the new limit is
 * pulled down to it, and the ramp restarts from the current game time. Does nothing if the limit is unchanged. */
void Ramp_SetMax(RampedValue *ramp, f32 max)
{
    if (ramp->max == max) {
        return;
    }
    if (max > RAMP_LIMIT) {
        max = RAMP_LIMIT;
    }
    ramp->max = max;
    if (ramp->value > max) {
        ramp->value = max;
    }
    if (ramp->target > max) {
        ramp->target = max;
    }
    ramp->start_time = g_gameTime;
}
