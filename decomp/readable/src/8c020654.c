#include "game.h"

/* The script counter of an entity's running motion. 0 when there is no entity, its kind has no motion,
 * or no motion is on. */
s32 Entity_GetMotionPc(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    s32 id;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < 2) {
        return 0;
    }
    if ((entity->motion.flags & ENTITY_MOTION_ON) == 0) {
        return 0;
    }
    return entity->motion.pc;
}
