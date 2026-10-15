#include "game.h"

/* The green component of a light entity's colour; 0 when the entity is not a light (or the id is none). */
f32 Entity_GetLightColorG(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    Light *light;
    u32 index;

    if (entity_id == ENTITY_NONE) {
        return 0.0f;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    index = (u32)entity_id - 1;
    world = g_world;
    entity = world->entities[index];
    if (entity->desc->kind < ENTITY_KIND_LIGHT) {
        return 0.0f;
    }
    light = (Light *)entity->body;
    /* Light field at 0x38 is not declared in the headers given: accessed by offset. */
    return *(f32 *)((u8 *)light + 0x38);
}
