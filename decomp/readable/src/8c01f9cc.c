#include "game.h"

/* Detaches an entity from what it is attached to: clears its ATTACHED state and its attach id. Id 0 does
 * nothing, ENTITY_SELF means the current entity, and kinds below ENTITY_KIND_MIN_ATTACH have no attach data. */
void Entity_Detach(s32 entity_id)
{
    Entity **entities;
    Entity *entity;
    u32 index;
    s32 kind;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    index = (u32)entity_id;
    if (entity_id == ENTITY_SELF) {
        index = (u32)g_currentEntityId;
    }
    entities = g_world->entities;
    entity = entities[index - 1];
    kind = entity->desc->kind;
    if (kind >= ENTITY_KIND_MIN_ATTACH) {
        entity->state_flags &= ~ENTITY_STATE_ATTACHED;
        entity->ext.base->attach_id = 0;
    }
}
