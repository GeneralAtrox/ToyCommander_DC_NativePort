#include "game.h"

/* Sets the forward acceleration of a kind 10 unit from its boost, brake and throttle. Boost overrides the rest. */
void Body_SetK10Drive(UnitBodyK10 *body, s32 brake, s32 boost, f32 throttle)
{
    if (boost != 0) {
        body->fwd_accel = body->drive_130;
        body->value_13c = 1.0f;
        return;
    }

    if (brake != 0) {
        body->value_13c = body->value_134;
    } else {
        body->value_13c = 1.0f;
    }

    if (throttle > 0.0f) {
        body->fwd_accel = throttle * body->drive_fwd;
    } else if (throttle < 0.0f) {
        body->fwd_accel = throttle * body->drive_back;
    } else {
        body->fwd_accel = 0.0f;
    }
}
