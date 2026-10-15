#include "game.h"

/* C library sqrtf (the SH-4 fsqrt gives the same correctly rounded result). */
f32 sqrtf(f32 x);

/* Speed of an entity: the length of its body's velocity. id 0 means no entity, id -1 the current entity.
 * Entities of kind 9 or lower have no speed. */
f32 Entity_GetSpeed(s32 id)
{
    GameWorld *world;
    Entity *entity;

    if (id == 0) {
        return 0.0f;
    }
    if (id == -1) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind <= 9) {
        return 0.0f;
    }
    return sqrtf(Vec3_LengthSq(&entity->body->dyn.velocity));
}
