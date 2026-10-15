#include "game.h"

/* Sets value_150 of an entity of kind 9 or more. The first non-zero value makes the entity play sound
 * 0x40000007 with no position. ENTITY_NONE does nothing; ENTITY_SELF is the current entity. */
void Entity_SetValue150(s32 entity_id, u32 value)
{
    Entity *entity;
    EntityExtB *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    entity = g_world->entities[entity_id - 1];
    if (entity->desc->kind < 9) {
        return;
    }

    ext = entity->ext.b;
    if (value != 0 && ext->value_150 == 0) {
        Entity_PlaySoundAt(entity, 0x40000007, NULL);
    }
    ext->value_150 = value;
}
