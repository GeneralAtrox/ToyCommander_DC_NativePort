#include "game.h"

/* Scales the acceleration of an entity on list A. entity_id -1 means the current entity. */
void Entity_SetAccelScale(s32 entity_id, f32 scale)
{
    s32 id;
    Entity *entity;
    EntityExtA *ext;
    f32 accel_unit;

    if (entity_id == 0) {
        return;
    }
    id = entity_id;
    if (entity_id == -1) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return;
    }
    ext = entity->ext.a;
    accel_unit = 0.00019999997f;
    ext->accel_scale = scale * accel_unit;
}
