#include "game.h"

/* Speed of an entity: the length of its body's velocity. id 0 means no entity, id -1 the current entity.
 * Entities of kind 9 or lower have no speed. */
f32 Entity_GetSpeed(s32 id)
{
    GameWorld *world;
    Entity *entity;
    Vec3 *velocity;
    f32 length_sq;

    if (id == ENTITY_NONE) {
        sh4_set_r(4, 0u);
        return 0.0f;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind <= 9) {
        sh4_set_r(4, (u32)(uintptr_t)entity);
        return 0.0f;
    }
    velocity = &entity->body->dyn.velocity;
    sh4_set_r(4, (u32)(uintptr_t)velocity);
    length_sq = Vec3_LengthSq(velocity);
    return sh4_fsqrt_rm(length_sq);
}
