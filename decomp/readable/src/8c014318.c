#include "game.h"

/* Sets the drive of a kind 10 unit from its controls. Boost gives the boost acceleration and full scale;
 * otherwise the throttle scales the forward or backward drive, and brake picks the scale. */
void Body_SetK10Drive(UnitBodyK10 *body, s32 brake, s32 boost, f32 throttle)
{
    f32 *accel_scale = (f32 *)((u8 *)body + 0x13c);
    f32 boost_accel;
    f32 brake_scale;

    if (boost != 0) {
        boost_accel = *(f32 *)((u8 *)body + 0x130);
        BODY_FWD_ACCEL(body) = boost_accel;
        *accel_scale = 1.0f;
        return;
    }

    if (brake != 0) {
        brake_scale = *(f32 *)((u8 *)body + 0x134);
        *accel_scale = brake_scale;
    } else {
        *accel_scale = 1.0f;
    }

    if (throttle > 0.0f) {
        BODY_FWD_ACCEL(body) = throttle * BODY_TILT_SCALE_FWD(body);
    } else if (throttle < 0.0f) {
        BODY_FWD_ACCEL(body) = throttle * BODY_TILT_SCALE_BACK(body);
    } else {
        BODY_FWD_ACCEL(body) = 0.0f;
    }
}
