#include "game.h"

/* Makes thread the entity's main script thread. Entity ids are 1-based. */
void Entity_SetScriptThread(s32 entity_id, s32 thread)
{
    GameWorld *world = g_world;
    Entity *entity = world->entities[entity_id - 1];

    ENTITY_SCRIPT_THREAD(entity) = thread;
}
