#include "game.h"

/* Restarts an entity's motion from its saved previous state, then disables its body
 * if the motion is still flagged and the entity's body was disabled for it. */
void Entity_RestoreMotion(s32 entity_id)
{
    GameWorld *world = g_world;
    Entity *entity = world->entities[entity_id - 1];

    Mem_Copy(ENTITY_MOTION(entity), ENTITY_MOTION_PREV(entity), ENTITY_MOTION_SIZE);

    if ((ENTITY_MOTION(entity)->flags & ENTITY_MOTION_FLAG_4) != 0u) {
        if ((entity->state_flags & ENTITY_STATE_MOTION_BODY) != 0u) {
            entity->body->flags |= RIGID_DISABLED;
        }
    }
}
