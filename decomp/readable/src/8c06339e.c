#include "game.h"

/* Recomputes ang_momentum from ang_velocity, through the world-space inertia matrix. */
void RigidDyn_SetMomentumFromVelocity(RigidDynamics *dyn)
{
    Vec3 *momentum = &dyn->ang_momentum;
    const Mat3 *inertia = &dyn->inv_inertia_world;
    const Vec3 *velocity = &dyn->ang_velocity;

    Mat3_MulVec3Transposed(momentum, inertia, velocity, 0.0f, 0.0f, 0.0f, 0.0f);
}
