#include "game.h"

/* Address of byte `offset` in the kind data (Entity.ext) of an entity. ENTITY_SELF means the current entity. */
u8 *Entity_GetExtField(s32 entity_id, s32 offset)
{
    s32 id = entity_id;
    Entity *entity;

    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    return (u8 *)entity->ext.a + offset;
}
