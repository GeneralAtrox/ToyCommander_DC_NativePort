#include "game.h"

/* 1 if the entity (ENTITY_SELF = the current entity) is of kind ENTITY_KIND_MIN_ACCEL or more and has
 * ENTITY_STATE_FLAG_200 set, else 0. */
s32 Entity_GetFlag200(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    s32 id;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ACCEL) {
        return 0;
    }
    if ((entity->state_flags & ENTITY_STATE_FLAG_200) == 0) {
        return 0;
    }
    return 1;
}
