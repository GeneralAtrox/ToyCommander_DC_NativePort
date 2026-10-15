#include "game.h"

/* Sets the motor sound of a kind-11 unit. The speed is the body's velocity along its up axis (the third column
 * of its rotation). A unit on the fuel meter plays at its full speed when moving up; otherwise it plays at a
 * fixed 0.5 and stops when it is not moving up or down. */
void Unit_UpdateMotorSoundK11(Entity *e)
{
    RigidBody *body = e->body;
    UnitExt *unit = e->ext.unit;
    Mat3 rot_t;
    f32 up_speed;
    f32 len_sq;
    f32 speed;

    Mat3_Transpose(&rot_t, &body->xform.rot);
    up_speed = Vec3_Dot(&body->dyn.velocity, &rot_t.row[2]);

    if (unit->meter_shown > 0) {
        if (up_speed < 0.0f) {
            speed = 0.0f;
        } else {
            len_sq = Vec3_LengthSq(&body->dyn.velocity);
            speed = sh4_fsqrt_rm(len_sq);
        }
    } else {
        if (up_speed == 0.0f) {
            Unit_StopMotorSound(e);
            return;
        }
        if (up_speed < 0.0f) {
            speed = 0.0f;
        } else {
            speed = 0.5f;
        }
    }

    Unit_StartMotorSound(e, speed);
}
