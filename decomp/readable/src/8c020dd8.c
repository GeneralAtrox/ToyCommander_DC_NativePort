#include "game.h"

/* Links an entity to another one, or clears its link when other_id is ENTITY_NONE. Only list A entities
 * (kinds 7 and 8) can be linked, and only to an entity of kind 2 or more. */
void Entity_SetLink(s32 entity_id, s32 other_id)
{
    Entity **entities;
    Entity *entity;
    Entity *other;
    s32 kind;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    entities = g_world->entities;
    entity = entities[entity_id - 1];
    kind = entity->desc->kind;
    if (kind < ENTITY_KIND_FIRST_BODY || kind > 8) {
        return;
    }

    if (other_id == ENTITY_NONE) {
        if ((entity->state_flags & ENTITY_STATE_LINKED) == 0) {
            return;
        }
        ENTITY_LINK(entity) = NULL;
        entity->state_flags &= ~ENTITY_STATE_LINKED;
        return;
    }

    other = entities[other_id - 1];
    if (other->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    ENTITY_LINK(entity) = other;
    entity->state_flags |= ENTITY_STATE_LINKED;
}
