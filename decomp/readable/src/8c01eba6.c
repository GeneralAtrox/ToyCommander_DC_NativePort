#include "game.h"

/* The health of an entity: a unit's current health. An entity without a unit (kind below 7) reports
 * 0x7fffffff, and ENTITY_NONE reports 0. */
s32 Entity_GetHealth(s32 entity_id)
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
    if (entity->desc->kind >= ENTITY_KIND_FIRST_BODY) {
        return ENTITY_UNIT(entity)->health;
    }
    return 0x7fffffff;
}
