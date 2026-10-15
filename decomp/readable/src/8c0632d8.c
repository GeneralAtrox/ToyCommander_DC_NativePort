#include "game.h"

/* Fills in a rigid body's motion state from its initial values, then computes its world-space inertia. */
void RigidDyn_Init(RigidDynamics *dyn, const Mat3 *rot, const Mat3 *inv_inertia, const Vec3 *accel, const Vec3 *velocity, const Vec3 *torque, const Vec3 *ang_velocity, u32 unknown_88, RigidStepFn pre_step, RigidStepFn post_step, f32 mass)
{
    dyn->inv_inertia = *inv_inertia;
    dyn->mass = mass;
    dyn->accel = *accel;
    dyn->velocity = *velocity;
    dyn->torque = *torque;
    dyn->ang_velocity = *ang_velocity;

    RigidDyn_UpdateWorldInertia(dyn, rot);

    dyn->unknown_88 = unknown_88;
    dyn->pre_step = pre_step;
    dyn->post_step = post_step;
}
