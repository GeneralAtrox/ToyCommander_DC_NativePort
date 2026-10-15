#include "game.h"

/* Starts (param_1 > 0) or stops (param_1 == 0) the motion-weight flag of an entity of kind 2 or more, and sets
 * the two weight floats at EntityMotion + 0x24 and + 0x28 to param_1. Negative weights are ignored. */
void Entity_SetMotionSpeed(f32 speed, s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    EntityMotion *motion;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    if (0.0f > speed) {
        return;
    }
    motion = ENTITY_MOTION(entity);
    if (speed == 0.0f) {
        motion->flags &= ~0x40u;
    } else {
        motion->flags |= 0x40u;
    }
    /* EntityMotion has no declared fields for these two weights. */
    *(f32 *)((u8 *)motion + 0x24) = speed;
    *(f32 *)((u8 *)motion + 0x28) = speed;
}
