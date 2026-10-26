#include "game.h"

/* One integration step of a rigid body: moves the position and velocity, updates the angular momentum and the
 * angular velocity, then turns the orientation (xf->rot) about the angular velocity by dt * |angular velocity|.
 * The pre_step and post_step hooks run before and after the step. */
void RigidDynamics_Integrate(RigidDynamics *dyn, Transform *xf)
{
    Vec3 vel_delta;
    Vec3 axis;
    Quat orient;
    Quat delta;
    f32 accel_weight;
    f32 step_sq;
    f32 ang_speed_sq;
    f32 turn_sq;
    f32 turn;
    s32 angle;

    if (dyn->pre_step != NULL) {
        dyn->pre_step(xf, dyn);
    }

    vel_delta.x = dyn->accel.x * g_timeStep;
    vel_delta.y = dyn->accel.y * g_timeStep;
    vel_delta.z = dyn->accel.z * g_timeStep;

    /* position += velocity * dt, then position += accel_weight * vel_delta */
    xf->pos.x = sh4_fmac(g_timeStep, dyn->velocity.x, xf->pos.x);
    xf->pos.y = sh4_fmac(g_timeStep, dyn->velocity.y, xf->pos.y);
    xf->pos.z = sh4_fmac(g_timeStep, dyn->velocity.z, xf->pos.z);

    accel_weight = (g_timeStep + 1.0f) * 0.5f;
    xf->pos.x = sh4_fmac(accel_weight, vel_delta.x, xf->pos.x);
    xf->pos.y = sh4_fmac(accel_weight, vel_delta.y, xf->pos.y);
    xf->pos.z = sh4_fmac(accel_weight, vel_delta.z, xf->pos.z);

    dyn->velocity.x += vel_delta.x;
    dyn->velocity.y += vel_delta.y;
    dyn->velocity.z += vel_delta.z;

    dyn->ang_momentum.x = sh4_fmac(g_timeStep, dyn->torque.x, dyn->ang_momentum.x);
    dyn->ang_momentum.y = sh4_fmac(g_timeStep, dyn->torque.y, dyn->ang_momentum.y);
    dyn->ang_momentum.z = sh4_fmac(g_timeStep, dyn->torque.z, dyn->ang_momentum.z);

    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);

    /* turn_sq = (dt * |ang_velocity|)^2, with Vec3_LengthSq giving |ang_velocity|^2 */
    step_sq = g_timeStep * g_timeStep;
    ang_speed_sq = Vec3_LengthSq(&dyn->ang_velocity);
    turn_sq = step_sq * ang_speed_sq;
    if (turn_sq > 1e-6f) {
        Quat_FromMat3(&orient, &xf->rot);
        Vec3_Normalize(&axis, &dyn->ang_velocity);
        turn = sh4_fsqrt_rm(turn_sq);
        /* 65536 units per turn, so 65536 / (2 * pi) units per radian */
        angle = sh4_ftrc(turn * 10430.378f);
        Quat_FromAxisAngle(&delta, &axis, -angle);
        Quat_Mul(&orient, &orient, &delta);
        Mat3_FromQuat(&xf->rot, &orient);
    }

    if (dyn->post_step != NULL) {
        dyn->post_step(xf, dyn);
    }
}
