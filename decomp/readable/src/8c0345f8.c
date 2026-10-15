#include "game.h"

/* Forces on a ballistic projectile. Gravity, scaled by the mass, becomes the acceleration. The linear and angular
 * velocities are capped in length, and their drag terms feed the acceleration and the torque. With clear set,
 * only the acceleration and the torque are zeroed. */
void Physics_ApplyForcesBallistic(struct Projectile *proj, RigidDynamics *dyn, s32 clear)
{
    Vec3 drag;
    Mat3 inv_inertia;
    f32 speed;
    f32 ang_speed;
    f32 ang_momentum_len;

    if (clear != 0) {
        Vec3_Fill(&dyn->accel, 0.0f);
        Vec3_Fill(&dyn->torque, 0.0f);
        return;
    }

    Vec3_Scale(&dyn->accel, &proj->gravity, dyn->mass * 0.01f);
    Vec3_Fill(&dyn->torque, 0.0f);

    /* Cap the linear velocity at length 2. */
    speed = Vec3_Length(&dyn->velocity);
    if (speed > 2.0f) {
        Vec3_Scale(&dyn->velocity, &dyn->velocity, 2.0f / speed);
    }

    /* Drag on the velocity, added to the acceleration. */
    if (speed > 0.0f) {
        Vec3_Scale(&drag, &dyn->velocity, -0.00059999997f);
        Vec3_AddTo(&dyn->accel, &drag);
    }

    /* Cap the angular velocity at length 0.01, then derive the angular momentum from it. */
    ang_speed = Vec3_Length(&dyn->ang_velocity);
    if (ang_speed > 0.01f) {
        Vec3_Scale(&dyn->ang_velocity, &dyn->ang_velocity, 0.01f / ang_speed);
        Mat3_Invert(&inv_inertia, &dyn->inv_inertia_world, 0.0f, 0.0f);
        Mat3_MulVec3(&dyn->ang_momentum, &inv_inertia, &dyn->ang_velocity);
    }

    /* Drag on the angular momentum, applied as torque. */
    ang_momentum_len = Vec3_Length(&dyn->ang_momentum);
    if (ang_momentum_len > 0.0f) {
        Vec3_Scale(&dyn->torque, &dyn->ang_momentum, -0.00059999997f);
    }
}
