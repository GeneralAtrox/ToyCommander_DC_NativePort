#include "game.h"

/* Pre-step hook of a rigid body: updates the world-space inverse inertia, derives the angular velocity from the
 * angular momentum, then runs the owner's force step and clears the body's word at 0x110. */
void Physics_PreStepA(Transform *unused_xf, RigidDynamics *dyn)
{
    Entity *entity;
    RigidBody *body;

    (void)unused_xf;
    entity = (Entity *)(uintptr_t)dyn->unknown_88;
    body = entity->body;

    Mat3_RotateInertia(&dyn->inv_inertia_world, &body->xform.rot, &dyn->inv_inertia);
    if (g_frameTicks != 0) {
        Mat3_Scale(&dyn->inv_inertia_world, &dyn->inv_inertia_world, 1.0f / g_timeStep);
    }
    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);
    Physics_ApplyForcesA(entity, dyn, (s32)body->flags);
    body->unknown_110 = 0;
}
