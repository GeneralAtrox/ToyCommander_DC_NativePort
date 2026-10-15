#include "game.h"

/* Stores value in the kind data of an entity of kind 9 or more. ENTITY_SELF means the current entity. */
void Entity_SetValue158(s32 entity_id, u32 value)
{
    GameWorld *world;
    Entity *entity;
    EntityExtA *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_158) {
        return;
    }
    ext = entity->ext.a;
    /* EntityExtA has no field at 0x158 yet */
    *(u32 *)((u8 *)ext + 0x158) = value;
}
