#include "game.h"

/* Zeroes every motion vector of the body, leaving its inertia and hooks alone. */
void RigidDynamics_ClearMotion(RigidDynamics *dyn)
{
    Vec3_Fill(&dyn->accel, 0.0f);
    Vec3_Fill(&dyn->velocity, 0.0f);
    Vec3_Fill(&dyn->torque, 0.0f);
    Vec3_Fill(&dyn->ang_momentum, 0.0f);
    Vec3_Fill(&dyn->ang_velocity, 0.0f);
}
