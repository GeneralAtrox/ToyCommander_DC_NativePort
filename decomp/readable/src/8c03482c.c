#include "game.h"

f32 sqrtf(f32 x);

/* Puts a body to sleep once it has been still for long enough, else counts a still frame. Returns 1 when it slept.
 * The body's rest pose is re-taken whenever it moves. */
s32 RigidBody_CheckSleep(RigidBody *body)
{
    f32 sqrt_dt;
    f32 speed_sq;
    f32 spin_dot;
    f32 cos_limit;
    f32 moved_sq;
    f32 axis_x_dot;
    f32 axis_y_dot;

    Vec3_Quantize(&body->dyn.torque);
    Vec3_Quantize(&body->dyn.ang_momentum);
    Vec3_Quantize(&body->dyn.ang_velocity);
    Vec3_Quantize(&body->dyn.accel);
    Vec3_Quantize(&body->dyn.velocity);

    sqrt_dt = sqrtf(g_timeStep);

    if ((f32)body->still_frames * sqrt_dt > 100.0f) {
        speed_sq = Vec3_LengthSq(&body->dyn.torque);
        if (0.01f > speed_sq) {
            spin_dot = Vec3_Dot(&body->dyn.torque, &body->dyn.ang_velocity);
            /* NaN is not negative here, as in the original compare */
            if (!(spin_dot < 0.0f)) {
                RigidBody_Sleep(body);
                return 1;
            }
        }
    }

    if ((f32)body->still_frames * sqrt_dt > 200.0f) {
        RigidBody_Sleep(body);
        return 1;
    }

    /* A small angle: the cosine is the limit a rest axis may move by. */
    cos_limit = Math_Cos(0x200);
    moved_sq = Vec3_DistanceSq(&body->xform.pos, &body->rest_pos);

    if (!(moved_sq > 16.0f)) {
        axis_x_dot = Vec3_Dot(&body->xform.rot.row[0], &body->rest_axis_x);
        if (axis_x_dot > cos_limit) {
            axis_y_dot = Vec3_Dot(&body->xform.rot.row[1], &body->rest_axis_y);
            if (axis_y_dot > cos_limit) {
                body->still_frames++;
                return 0;
            }
        }
    }

    body->rest_pos = body->xform.pos;
    body->rest_axis_x = body->xform.rot.row[0];
    body->rest_axis_y = body->xform.rot.row[1];
    body->still_frames = 0;
    return 0;
}
