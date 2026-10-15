#include "game.h"

/* Sets or clears ENTITY_STATE_FLAG_10000000 on an entity whose kind is ENTITY_KIND_UNIT_K10 or higher.
 * ENTITY_NONE does nothing and ENTITY_SELF means the current entity. */
void Entity_SetFlag10000000(s32 id, s32 on)
{
    Entity *entity;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_UNIT_K10) {
        return;
    }
    if (on == 0) {
        entity->state_flags &= ~ENTITY_STATE_FLAG_10000000;
    } else {
        entity->state_flags |= ENTITY_STATE_FLAG_10000000;
    }
}
