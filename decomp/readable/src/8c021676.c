#include "game.h"

/* Sets the steering input (EntityExtB.value_15c) of a list B entity, clamped to -1..1. Entities of a lower
 * kind have no such field and are left alone. */
void Entity_SetValue15C(s32 id, f32 value)
{
    GameWorld *world;
    Entity *entity;
    EntityExtB *ext;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_UNIT_K10) {
        return;
    }
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < -1.0f) {
        value = -1.0f;
    }
    ext = entity->ext.b;
    ext->value_15c = value;
}
