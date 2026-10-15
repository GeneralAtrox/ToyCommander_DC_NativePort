#include "game.h"

/* The value at ext + 0x118 of an entity with a RigidBody (kind 7 or more); 0 for no entity or a lower kind.
 * ENTITY_SELF means the current entity. */
u32 Entity_GetValue118(s32 entity_id)
{
    Entity **entities;
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entities = g_world->entities;
    entity = entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return 0;
    }
    /* EntityExtBase has no field at 0x118 (value_118, unnamed in context.md). */
    return *(u32 *)((u8 *)entity->ext.base + 0x118);
}
