#include "game.h"

/* Sets the far distance of a light entity (kind 3): the light, then its grid node, then marks the entity changed. */
void Entity_SetLightFar(s32 entity_id, f32 dist)
{
    GameWorld *world;
    Entity *entity;
    Light *light;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind != ENTITY_KIND_LIGHT) {
        return;
    }
    light = (Light *)entity->body;
    Light_SetFar(light, dist);
    (void)GridNode_Refresh(&entity->grid);
    entity->state_flags |= ENTITY_STATE_CHANGED;
}
