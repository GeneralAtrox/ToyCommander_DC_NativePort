#include "game.h"

/* Sets the drive value of a kind 12 body: the boost value while boosting, else the throttle scaled by the
 * backward or forward scale, chosen by the sign of the throttle. */
void Body_SetK12Drive(UnitBodyK12 *body, s32 boost, f32 throttle)
{
    f32 scale;

    if (boost != 0) {
        BODY_FWD_ACCEL(body) = *(f32 *)((u8 *)body + 0x130);
        return;
    }

    if (throttle < 0.0f) {
        scale = BODY_TILT_SCALE_BACK(body);
    } else {
        scale = BODY_TILT_SCALE_FWD(body);
    }
    BODY_FWD_ACCEL(body) = throttle * scale;
}
