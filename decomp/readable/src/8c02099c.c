#include "game.h"

/* Stores value in the value_114 word of an entity. Nothing happens for ENTITY_NONE or for an entity whose kind
 * is below ENTITY_KIND_MIN_ACCEL, since only the higher kinds have that word. */
void Entity_SetValue114(s32 entity_id, u32 value)
{
    s32 id;
    Entity *entity;
    EntityExtBase *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ACCEL) {
        return;
    }
    ext = entity->ext.base;
    ext->value_114 = value;
}
