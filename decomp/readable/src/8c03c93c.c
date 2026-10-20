#include "game.h"

/* Sets the yaw torque of a kind 11 unit: steer scaled by the body's yaw scale. */
void Body_SetK11Yaw(UnitBodyK11 *body, f32 steer)
{
    body->value_144 = steer * body->yaw_scale;
}
