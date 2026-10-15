#include "game.h"

/* Sets the acceleration direction of an entity. Only kinds from ENTITY_KIND_MIN_ACCEL on have the field. */
void Entity_SetAccelDir(f32 x, f32 y, f32 z, s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    EntityExtA *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ACCEL) {
        return;
    }
    ext = entity->ext.a;
    ext->accel_dir.x = x;
    ext->accel_dir.y = y;
    ext->accel_dir.z = z;
}
