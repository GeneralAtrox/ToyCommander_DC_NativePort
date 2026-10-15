#include "game.h"

/* Holds or releases the rigid body of an entity. entity_id -1 means the current entity; 0 does nothing.
 * Only entities with a rigid body (kind >= 7) are affected. */
void Entity_SetBodyHeld(s32 entity_id, s32 held)
{
    Entity *entity;
    RigidBody *body;

    if (entity_id == 0) {
        return;
    }
    if (entity_id == -1) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    if (entity->desc->kind < 7) {
        return;
    }
    body = entity->body;
    if (held == 0) {
        body->flags &= ~RIGID_HELD;
        return;
    }
    if (body->flags & RIGID_HELD) {
        return;
    }
    RigidBody_Sleep(body);
    body->flags |= RIGID_HELD;
}
