#include "game.h"

/* Sets the attachment of an entity of list B (kinds 10 to 12). attach_id 0 detaches it; a detach also clears the
 * entity's two floats at EntityExtB + 0x15c and + 0x160 (not named in the headers). ENTITY_SELF means the current
 * entity. */
void Entity_SetAttach(s32 entity_id, s32 attach_id)
{
    s32 id;
    Entity *entity;
    s32 kind;
    EntityExtB *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        id = g_currentEntityId;
    } else {
        id = entity_id;
    }

    entity = g_world->entities[id - 1];
    kind = entity->desc->kind;
    if (kind != 10 && kind != 11 && kind != 12) {
        return;
    }

    ext = entity->ext.b;
    if ((entity->state_flags & ENTITY_STATE_ATTACHED) != 0 && attach_id == 0) {
        *(f32 *)((u8 *)ext + 0x15c) = 0.0f;
        *(f32 *)((u8 *)ext + 0x160) = 0.0f;
        ext->attach_id = 0;
        entity->state_flags &= ~ENTITY_STATE_ATTACHED;
        return;
    }

    ext->attach_id = attach_id;
    if (attach_id > 0) {
        entity->state_flags |= ENTITY_STATE_ATTACHED;
    }
}
