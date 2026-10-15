#include "game.h"

/* Sets the motor sound of a K12 unit: while the unit is controlled, the sound follows its throttle ramp; otherwise
 * it follows the speed along the body's forward axis, and stops when the unit does not move. */
void Unit_UpdateMotorSoundK12(Entity *e)
{
    RigidBody *body = e->body;
    UnitExt *unit = e->ext.unit;
    Mat3 rot_transposed;
    f32 forward_speed;
    f32 intensity;

    Mat3_Transpose(&rot_transposed, &body->xform.rot);
    forward_speed = Vec3_Dot(&body->dyn.velocity, &rot_transposed.row[2]);

    if (unit->meter_shown > 0) {
        intensity = Ramp_Update(&unit->throttle);
        if (intensity < 0.0f) {
            intensity = intensity * -0.5f;
        }
    } else {
        if (forward_speed == 0.0f) {
            Unit_StopMotorSound(e);
            return;
        }
        if (forward_speed < 0.0f) {
            intensity = 0.25f;
        } else {
            intensity = 0.5f;
        }
    }

    Unit_StartMotorSound(e, intensity);
}
