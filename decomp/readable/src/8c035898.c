#include "game.h"

/* Integrates a body that is awake and not held, and marks the entity as moved if its pose changed. */
void Physics_StepEntityA(Entity *entity)
{
    RigidBody *body;
    Transform before;

    body = entity->body;
    if (body->flags != 0u) {
        return;
    }
    if (RigidBody_CheckSleep(body)) {
        return;
    }

    before = body->xform;
    RigidDynamics_Integrate(&body->dyn, &body->xform);
    if (Transform_Equal(&before, &body->xform)) {
        return;
    }

    entity->event_flags |= ENTITY_EVENT_MOVED;
}
