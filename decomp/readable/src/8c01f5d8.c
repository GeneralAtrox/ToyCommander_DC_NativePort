#include "game.h"

/* Sets the inner cone angle of a light entity. The light stores the squared tangent of half the angle. */
void Entity_SetLightConeInner(s32 entity_id, s32 angle)
{
    GameWorld *world;
    Entity *entity;
    Light *light;
    s32 id;
    f32 tan_half;

    if (entity_id == ENTITY_NONE) {
        return;
    }

    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind != ENTITY_KIND_LIGHT) {
        return;
    }

    light = (Light *)entity->body;
    tan_half = Math_Tan((u32)(angle / 2));
    Light_SetConeInner(light, tan_half);
    GridNode_Refresh(&entity->grid);
    entity->state_flags |= ENTITY_STATE_CHANGED;
}
