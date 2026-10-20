#include "game.h"

/* Sets the yaw torque (value_144) from the steering input, scaled by the yaw scale. */
void Body_SetK11YawLanded(UnitBodyK11 *body, f32 steer)
{
    f32 yaw_scale = body->yaw_scale;

    body->value_144 = steer * yaw_scale;
}
