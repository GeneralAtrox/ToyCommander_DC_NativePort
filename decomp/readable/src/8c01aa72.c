#include "game.h"

/* Sets the K12 boat's drive force: a boost replaces it with the lift value, otherwise the throttle
 * is scaled by the reverse or forward speed. */
void Body_SetK12Drive(UnitBodyK12 *body, s32 boost, f32 throttle)
{
    f32 force;

    if (boost != 0) {
        body->value_138 = body->value_130;
        return;
    }

    if (0.0f > throttle) {
        force = body->speed_back;
    } else {
        force = body->speed_fwd;
    }
    body->value_138 = throttle * force;
}
