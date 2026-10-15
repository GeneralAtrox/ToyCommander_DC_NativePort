#include "game.h"

/* Steps the rigid body of a kind-10 entity: integrates it, flags a move, and refreshes the world-space inertia. */
void Physics_StepEntityKind10(Entity *entity)
{
    RigidBody *body = entity->body;
    RigidDynamics *dyn = &body->dyn;
    Transform before;
    f32 speed;

    if (body->flags != 0) {
        return;
    }

    speed = Vec3_LengthSq(&dyn->velocity);
    if (speed < 1e-06f) {
        dyn->velocity.x = 0.0f;
        dyn->velocity.y = 0.0f;
        dyn->velocity.z = 0.0f;
    }

    before = body->xform;
    RigidDynamics_Integrate(dyn, &body->xform);

    if (Transform_Equal(&before, &body->xform) == 0) {
        entity->event_flags |= ENTITY_EVENT_MOVED;
    }

    Mat3_RotateInertia(&dyn->inv_inertia_world, &body->xform.rot, &dyn->inv_inertia);
    Mat3_Scale(&dyn->inv_inertia_world, &dyn->inv_inertia_world, 0.090909086f); /* 1/11 */

    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);
}
