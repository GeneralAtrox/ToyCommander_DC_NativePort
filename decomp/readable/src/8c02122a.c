#include "game.h"

/* The team (0..3) of a unit. Returns 0 for no entity and for entities of kind below 8. */
s32 Entity_GetTeam(s32 entity_id)
{
    Entity *entity;
    s32 kind;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    kind = entity->desc->kind;
    if (kind < 8) {
        return 0;
    }
    return ENTITY_UNIT(entity)->team;
}
