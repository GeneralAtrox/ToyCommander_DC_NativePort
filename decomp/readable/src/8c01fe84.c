#include "game.h"

/* Whether an entity is a body (kind 7 or more) that is held asleep by Entity_SetBodyHeld.
 * ENTITY_SELF means the current entity. */
s32 Entity_IsBodyHeld(s32 entity_id)
{
    s32 id;
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    id = entity_id;
    if (entity_id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return 0;
    }
    if ((entity->body->flags & RIGID_HELD) == 0) {
        return 0;
    }
    return 1;
}
