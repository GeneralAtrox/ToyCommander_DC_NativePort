#include "game.h"

/* Recomputes the body's world-space inverse inertia from its rotation, clears its motion and restarts the still check. */
void Entity_ResetBody(Entity *entity)
{
    RigidBody *body = entity->body;
    RigidDynamics *dyn = &body->dyn;

    Mat3_RotateInertia(&dyn->inv_inertia_world, &body->xform.rot, &dyn->inv_inertia);
    RigidDynamics_ClearMotion(dyn);

    body->still_frames = 0;
    body->unknown_110 = 0;
}
