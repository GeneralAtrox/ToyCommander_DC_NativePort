#include "game.h"

/* Puts an entity's body to sleep when asleep is nonzero, otherwise wakes it.
 * entity_id -1 means the current entity. Only entities of kind 7 and up have a body. */
void Entity_SetBodyAsleep(s32 entity_id, s32 asleep)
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
    if (asleep != 0) {
        RigidBody_Sleep(body);
        return;
    }
    if (body->flags & RIGID_ASLEEP) {
        entity->event_flags |= ENTITY_EVENT_WOKEN;
    }
    body->flags &= ~RIGID_ASLEEP;
}
