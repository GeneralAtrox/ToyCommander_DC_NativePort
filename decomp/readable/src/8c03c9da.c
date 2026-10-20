#include "game.h"

/* Sets a landed kind 11 unit's thrust: the boost thrust when boosting, else the thrust lerped from the low thrust
 * by the throttle, capped at 0.25. */
void Body_SetK11ThrustLanded(UnitBodyK11 *body, s32 boost, f32 throttle)
{
    f32 limit;
    f32 progress;
    f32 thrust;

    if (boost != 0) {
        body->value_140 = body->thrust_boost;
        return;
    }

    limit = 0.25f;
    progress = throttle;
    if (!(limit > throttle)) {
        progress = limit;
    }
    thrust = Math_LerpProgress(0.0f, body->thrust_low, limit, progress);
    body->value_140 = thrust;
}
