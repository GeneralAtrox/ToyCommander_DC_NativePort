#include "game.h"

/* Stores value, clamped to [-1, 1], in the list B data of entity id (id -1 means the current entity).
 * Does nothing for id 0 or for entities below kind 9. The field at +0x15c is not named in EntityExtB yet. */
void Entity_SetValue15C(s32 id, f32 value)
{
    GameWorld *world;
    Entity *entity;
    EntityExtB *ext;
    f32 clamped;

    if (id == 0) {
        return;
    }
    if (id == -1) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind <= 9) {
        return;
    }
    ext = entity->ext.b;
    clamped = value;
    if (value > 1.0f) {
        clamped = 1.0f;
    } else if (value < -1.0f) {
        clamped = -1.0f;
    }
    *(f32 *)((u8 *)ext + 0x15c) = clamped;
}
