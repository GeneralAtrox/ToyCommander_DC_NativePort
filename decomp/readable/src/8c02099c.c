#include "game.h"

/* Sets the value at +0x114 of an entity's list A kind data. Only entities of kind 7 and up have that data. */
void Entity_SetValue114(s32 entity_id, u32 value)
{
    Entity *entity;
    EntityExtA *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ACCEL) {
        return;
    }
    ext = entity->ext.a;
    *(u32 *)((u8 *)ext + 0x114) = value;
}
