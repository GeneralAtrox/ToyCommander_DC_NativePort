#include "game.h"

/* Sets the yaw torque (kind 11 body word 0x144) to the steering input scaled by the body's yaw scale. */
void Body_SetK11Yaw(UnitBodyK11 *body, f32 steer)
{
    f32 yaw_scale = body->yaw_scale;

    *(f32 *)((u8 *)body + 0x144) = steer * yaw_scale;
}
