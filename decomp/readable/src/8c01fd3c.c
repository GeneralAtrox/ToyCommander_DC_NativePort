#include "game.h"

/* Lets the physics run again for an entity by clearing its halted state. Only in group 9 scenes; id 0 is no entity
 * and ENTITY_SELF means the current entity. */
void Entity_ResumeById(s32 id)
{
    GameWorld *world;
    Entity *entity;

    if (g_sceneIsGroup9 == 0) {
        return;
    }
    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    entity->state_flags &= ~ENTITY_STATE_HALTED;
}
