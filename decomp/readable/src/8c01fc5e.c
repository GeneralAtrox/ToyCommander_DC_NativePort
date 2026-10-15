#include "game.h"

/* Sets or clears the blocking bit of an entity's state flags. ENTITY_SELF means the current entity.
 * Entities of kind below 5 are left unchanged. */
void Entity_SetBlocking(s32 entity_id, s32 on)
{
    s32 id;
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    if (entity->desc->kind < 5) {
        return;
    }
    if (on == 0) {
        entity->state_flags &= ~0x8u; /* blocking bit: not named in the headers */
    } else {
        entity->state_flags |= 0x8u;
    }
}
