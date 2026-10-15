#include "game.h"

/* Caps the linear velocity at length 2 and the angular velocity at length 0.01. For a moving spin the angular
 * momentum is the world inertia times the angular velocity, and the torque is that momentum scaled by a small
 * negative factor. */
void Entity_LimitBodyMotion2(Entity *ent)
{
    const f32 linear_speed_limit = 2.0f;
    const f32 ang_speed_limit = 0.01f;
    const f32 torque_factor = -0.0019999999f;
    RigidDynamics *dyn = &ent->body->dyn;
    Mat3 inertia_world;
    f32 speed;
    f32 scale;
    f32 ang_speed;
    f32 ang_momentum_len;

    dyn->accel.x = 0.0f;
    dyn->accel.y = 0.0f;
    dyn->accel.z = 0.0f;
    dyn->torque.x = 0.0f;
    dyn->torque.y = 0.0f;
    dyn->torque.z = 0.0f;

    speed = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->velocity));
    if (speed > linear_speed_limit) {
        scale = linear_speed_limit / speed;
        dyn->velocity.x = dyn->velocity.x * scale;
        dyn->velocity.y = dyn->velocity.y * scale;
        dyn->velocity.z = dyn->velocity.z * scale;
    }

    ang_speed = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->ang_velocity));
    if (ang_speed > ang_speed_limit) {
        scale = ang_speed_limit / ang_speed;
        dyn->ang_velocity.x = dyn->ang_velocity.x * scale;
        dyn->ang_velocity.y = dyn->ang_velocity.y * scale;
        dyn->ang_velocity.z = dyn->ang_velocity.z * scale;
        Mat3_Invert(&inertia_world, &dyn->inv_inertia_world, 0.0f, dyn->ang_velocity.y);
        Mat3_MulVec3(&dyn->ang_momentum, &inertia_world, &dyn->ang_velocity);
    }

    ang_momentum_len = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->ang_momentum));
    if (ang_momentum_len > 0.0f) {
        dyn->torque.x = dyn->ang_momentum.x * torque_factor;
        dyn->torque.y = dyn->ang_momentum.y * torque_factor;
        dyn->torque.z = dyn->ang_momentum.z * torque_factor;
    }
}
