#include "game.h"

/* Sets or clears ENTITY_STATE_ACTIVE on an entity. ENTITY_SELF means g_currentEntityId. Entities of kind below
 * ENTITY_KIND_MIN_FLAGS are left alone. */
void Entity_SetActive(s32 entity_id, s32 on)
{
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_FLAGS) {
        return;
    }
    if (on) {
        entity->state_flags |= ENTITY_STATE_ACTIVE;
    } else {
        entity->state_flags &= ~ENTITY_STATE_ACTIVE;
    }
}
