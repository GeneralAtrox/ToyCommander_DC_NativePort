#include "game.h"

/* Sets the colour of a light entity. Nothing changes, and the entity is not marked, when the colour is already set. */
void Entity_SetLightColor(f32 r, f32 g, f32 b, s32 entity_id)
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
    if (entity->desc->kind < ENTITY_KIND_LIGHT) {
        return;
    }

    light = (Light *)entity->body;
    if (r == light->color.r && g == light->color.g && b == light->color.b) {
        return;
    }

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    entity->state_flags |= ENTITY_STATE_CHANGED;
}
