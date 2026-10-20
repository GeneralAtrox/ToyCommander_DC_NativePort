#include "game.h"

/* Sets the motion speed of an entity (both weights). A negative speed is ignored; a speed of 0 clears the
 * 0x40 flag, any other speed sets it. */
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
    if (speed < 0.0f) {
        return;
    }
    motion = ENTITY_MOTION(entity);
    if (speed == 0.0f) {
        if ((motion->flags & 0x40u) != 0) {
            motion->flags &= ~0x40u;
        }
    } else {
        motion->flags |= 0x40u;
    }
    motion->weight_a = speed;
    motion->weight_b = speed;
}
