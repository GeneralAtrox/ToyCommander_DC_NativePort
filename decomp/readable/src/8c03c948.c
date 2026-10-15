#include "game.h"

/* Sets the kind 11 body's yaw torque (at +0x144, no declared field): steering times the yaw scale. */
void Body_SetK11YawLanded(UnitBodyK11 *body, f32 steer)
{
    f32 yaw_scale;

    yaw_scale = BODY_K11_YAW_SCALE(body);
    *(f32 *)((u8 *)body + 0x144) = steer * yaw_scale;
}
