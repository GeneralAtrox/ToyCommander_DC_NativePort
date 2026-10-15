#include "game.h"

/* A negative intensity is halved. */
static f32 scale_if_negative(f32 x)
{
    if (x < 0.0f) {
        x = x * -0.5f;
    }
    return x;
}

/* Updates the motor sound of a kind-10 unit. While the unit is metered or its throttle is moving, the throttle
 * ramp replaces the intensity. */
void Unit_UpdateMotorSoundK10(Entity *e, f32 intensity)
{
    RigidBody *body = e->body;
    UnitExt *unit = e->ext.unit;
    Mat3 rot_t;

    Mat3_Transpose(&rot_t, &body->xform.rot);
    Vec3_Dot(&body->dyn.velocity, &rot_t.row[2]);

    if (unit->meter_shown > 0 || unit->throttle.value != 0.0f) {
        intensity = scale_if_negative(Ramp_Update(&unit->throttle));
    }

    Unit_StartMotorSound(e, intensity);
}
