#include "game.h"

/* Switches a light entity on or off. Only entities of kind ENTITY_KIND_LIGHT have a light; the entity is marked
 * changed only when its light actually changes state. */
void Entity_SetLightOn(s32 entity_id, s32 on)
{
    GameWorld *world;
    Entity *entity;
    Light *light;
    s32 id;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    id = entity_id;
    if (entity_id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind != ENTITY_KIND_LIGHT) {
        return;
    }
    light = (Light *)entity->body;
    if (on == 0) {
        if ((light->flags & LIGHT_ON) == 0) {
            return;
        }
        light->flags &= ~LIGHT_ON;
    } else {
        if ((light->flags & LIGHT_ON) != 0) {
            return;
        }
        light->flags |= LIGHT_ON;
    }
    entity->state_flags |= ENTITY_STATE_CHANGED;
}
