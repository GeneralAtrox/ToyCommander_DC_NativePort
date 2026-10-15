#include "game.h"

/* 1 if the entity is a kind 6 entity whose timer is not set (its deadline is 0), else 0.
 * ENTITY_SELF means the current entity. */
s32 Entity_IsKind6Unset(s32 entity_id)
{
    GameWorld *world = g_world;
    s32 id = entity_id;
    Entity *entity;

    if (id == ENTITY_NONE) {
        return 0;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = world->entities[id - 1];
    if (entity->desc->kind != 6) {
        return 0;
    }
    if (ENTITY_UNIT(entity)->kind6_deadline != 0) {
        return 0;
    }
    return 1;
}
