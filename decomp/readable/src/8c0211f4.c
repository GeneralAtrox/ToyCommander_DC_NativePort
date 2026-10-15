#include "game.h"

/* Sets the list-A value word (EntityExtA.value_124) of an entity of kind 8 or more. Entity ids are 1-based;
 * ENTITY_NONE does nothing and ENTITY_SELF means the current entity. */
void Entity_SetValue124(s32 entity_id, u32 value)
{
    GameWorld *world;
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < 8) {
        return;
    }
    entity->ext.a->value_124 = value;
}
