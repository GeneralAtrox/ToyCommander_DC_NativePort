#include "game.h"

/* Returns 1 when the entity (ENTITY_SELF = the current one) is of a kind with a motion and its motion has
 * the 0x20 flag set, else 0. */
s32 Entity_TestMotionFlag20(s32 entity_id)
{
    GameWorld *world = g_world;
    Entity *entity;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return 0;
    }
    if ((entity->motion.flags & 0x20u) == 0u) {
        return 0;
    }
    return 1;
}
