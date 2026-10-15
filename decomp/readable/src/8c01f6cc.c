#include "game.h"

/* Sets the near distance of a light entity and refreshes its grid node. Other kinds are left alone. */
void Entity_SetLightNear(s32 entity_id, f32 dist)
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
    Light_SetNear(light, dist);
    GridNode_Refresh(&entity->grid);
    entity->state_flags |= ENTITY_STATE_CHANGED;
}
