#include "game.h"

/* Sets the throttle range of a track unit (kinds 10 to 12). The lower limit is the same for all of them; the
 * upper limit is 0.25 for kind 11 and 0.5 for kinds 10 and 12. Other kinds are left alone. */
void Unit_SetThrottleLimits(s32 kind, UnitExt *unit)
{
    f32 min_limit;
    f32 max_limit;

    if (kind == 11) {
        max_limit = 0.25f;
    } else if (kind == 10 || kind == 12) {
        max_limit = 0.5f;
    } else {
        return;
    }
    min_limit = -0.19999999f;
    Ramp_SetLimits(&unit->throttle, min_limit, max_limit);
}
