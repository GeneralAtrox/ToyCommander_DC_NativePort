#include "game.h"

/* Runs the kind function of each list A entity that another entity moved this frame (carried, linked or snapped). */
void World_RunListAFollowers(void)
{
    GameWorld *world;
    Entity *entity;
    u32 flags;

    world = g_world;
    if (world->list_a_count == 0) {
        return;
    }
    entity = world->list_a;
    while (entity != NULL) {
        flags = entity->state_flags;
        if ((flags & ENTITY_STATE_HALTED) == 0 && (flags & ENTITY_STATE_FOLLOWING) != 0) {
            if (entity->kind_fn != NULL) {
                entity->kind_fn(entity);
            }
        }
        entity = entity->ext.a->next;
    }
}
