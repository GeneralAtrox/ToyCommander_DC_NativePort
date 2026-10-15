#include "game.h"

/* Steps one kind-11 entity: stops it when nearly still, integrates its body, flags it as moved when its transform
 * changed, then recomputes the body's world-space inverse inertia and angular momentum terms. */
void Physics_StepEntityKind11(Entity *entity)
{
    RigidBody *body = entity->body;
    RigidDynamics *dyn = &body->dyn;
    Transform before;
    f32 speed;

    if (body->flags != 0) {
        return;
    }

    speed = Vec3_LengthSq(&dyn->velocity);
    if (speed < 1.0f) {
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
    Mat3_Scale(&dyn->inv_inertia_world, &dyn->inv_inertia_world, 0.090909086f);
    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);
}
