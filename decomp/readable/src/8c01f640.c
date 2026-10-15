#include "game.h"

/* Sets the outer cone angle of a light entity. The angle is a half angle in the
 * units Math_Tan takes; the light stores its tangent. Entities of other kinds are ignored. */
void Entity_SetLightConeOuter(s32 entity_id, s32 angle)
{
    s32 id;
    Entity **entities;
    Entity *entity;
    Light *light;
    f32 tan_half_angle;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        id = g_currentEntityId;
    } else {
        id = entity_id;
    }

    entities = g_world->entities;
    entity = entities[id - 1];
    if (entity->desc->kind != ENTITY_KIND_LIGHT) {
        return;
    }

    light = (Light *)entity->body;
    tan_half_angle = Math_Tan((u32)(angle / 2));
    Light_SetConeOuter(light, tan_half_angle);
    GridNode_Refresh(&entity->grid);
    entity->state_flags |= ENTITY_STATE_CHANGED;
}
