#include "game.h"

/* Returns the float at body + 0x34 of an entity (1-based id, ENTITY_SELF = the current one). Entities of
 * kind below 3 have no body, so the result is 0 for them and for id 0. */
f32 Entity_GetLightColorR(s32 entity_id)
{
    s32 param_r4 = entity_id;
    GameWorld *world;
    Entity *entity;
    u8 *body;

    if (param_r4 == ENTITY_NONE) {
        return 0.0f;
    }
    if (param_r4 == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_LIGHT) {
        return 0.0f;
    }
    body = (u8 *)entity->body;
    return *(f32 *)(body + 0x34);
}
