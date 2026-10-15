#include "game.h"

/* Sets or clears ENTITY_STATE_FLAG_200 on an entity. Only entities of kind ENTITY_KIND_MIN_ACCEL or more are
 * changed; ENTITY_SELF means the current entity. */
void Entity_SetFlag200(s32 entity_id, s32 on)
{
    GameWorld *world;
    Entity *entity;
    s32 id;

    if (entity_id == ENTITY_NONE) {
        return;
    }

    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ACCEL) {
        return;
    }

    if (on == 0) {
        entity->state_flags &= ~ENTITY_STATE_FLAG_200;
    } else {
        entity->state_flags |= ENTITY_STATE_FLAG_200;
    }
}
