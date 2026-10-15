#include "game.h"

/* Copies the motion transform of an entity onto its body while the motion is running.
 * entity_id -1 means the current entity. */
void Entity_ApplyMotionXform(s32 entity_id)
{
    Entity *entity;
    EntityMotion *motion;
    Transform *src;

    if (entity_id == 0) {
        return;
    }
    if (entity_id == -1) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    motion = ENTITY_MOTION(entity);
    if ((motion->flags & ENTITY_MOTION_ON) == 0) {
        return;
    }
    src = motion->xf;
    if (src == 0) {
        return;
    }
    entity->body->xform = *src;
}
