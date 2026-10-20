#include "game.h"

/* Sets the thrust of a K11 unit. A nonzero boost selects the boosted thrust. Otherwise the throttle
 * (from 0.25 up) is lerped between the low and high thrust. */
void Body_SetK11Thrust(UnitBodyK11 *body, s32 boost, f32 throttle)
{
    f32 elapsed = throttle;
    f32 thrust;

    if (boost != 0) {
        body->value_140 = body->thrust_boost;
        return;
    }

    if (!(0.25f > throttle)) {
        elapsed = throttle - 0.25f;
    }

    thrust = Math_LerpProgress(body->thrust_low, body->thrust_high, 0.75f, elapsed);
    body->value_140 = thrust;
}
