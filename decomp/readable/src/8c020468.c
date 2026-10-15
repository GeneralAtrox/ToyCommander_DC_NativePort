#include "game.h"

/* The blue component of a light entity's colour. Entities that are not lights (kind below
 * ENTITY_KIND_LIGHT) and the no-entity id give 0. */
f32 Entity_GetLightColorB(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    Light *light;

    if (entity_id == ENTITY_NONE) {
        return 0.0f;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_LIGHT) {
        return 0.0f;
    }
    light = (Light *)entity->body;
    /* Light colour blue component: not declared in Light yet, read at byte offset 0x3c. */
    return *(f32 *)((u8 *)light + 0x3c);
}
