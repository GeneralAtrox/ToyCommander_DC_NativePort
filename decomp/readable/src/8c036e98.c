#include "game.h"

/* Runs the kind function of each entity that is not moved or halted by another entity this frame, then expires
 * the entity's old events. */
void World_RunEntityFrames(void)
{
    s32 id;

    for (id = 1; id <= WORLD_ENTITY_COUNT(g_world); id++) {
        Entity *entity = g_world->entities[id - 1];

        if ((entity->state_flags & ENTITY_STATE_HALTED_A) == 0u
            && (entity->state_flags & ENTITY_STATE_FOLLOWING) == 0u) {
            if (entity->kind_fn != NULL) {
                entity->kind_fn(entity);
            }
        }
        Entity_ExpireEvents(id);
    }
}
