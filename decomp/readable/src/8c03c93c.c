#include "game.h"

/* Sets the kind 11 unit's yaw torque from the steering input, scaled by the body's yaw scale. */
void Body_SetK11Yaw(UnitBodyK11 *body, f32 steer)
{
    f32 yawScale = BODY_K11_YAW_SCALE(body);

    /* 0x144: the yaw torque (no macro for it in context.md) */
    *(f32 *)((u8 *)body + 0x144) = steer * yawScale;
}
