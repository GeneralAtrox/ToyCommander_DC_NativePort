#include "game.h"

/* Steers the unit's wheels by its steering value. The steering is reversed while the unit moves backwards,
 * which is when the velocity points against the third axis of the frame Mat3_Transpose writes. */
void Unit_UpdateSteerWheels(Entity *e)
{
    RigidBody *body = e->body;
    EntityExtB *ext = e->ext.b;
    Mat3 axes;
    f32 forward_speed;
    f32 steer;

    (void)(u32)(uintptr_t)Mat3_Transpose((Mat3 *)&axes, (const Mat3 *)body);

    forward_speed = Vec3_Dot(&body->dyn.velocity, &axes.row[2]);
    if (-0.01f > forward_speed) {
        steer = -ext->value_15c;
    } else {
        steer = ext->value_15c;
    }

    Unit_SteerWheels(steer, e);
}
