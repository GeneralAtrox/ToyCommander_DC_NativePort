#include "game.h"

/* A list A entity takes part in collisions unless it is halted; a halted-A entity takes part only while its
 * body is disabled. */
static int ListA_TakesPart(const Entity *entity)
{
    u32 flags = entity->state_flags;

    if ((flags & ENTITY_STATE_HALTED) != 0u) {
        return 0;
    }
    if ((flags & ENTITY_STATE_HALTED_A) == 0u) {
        return 1;
    }
    return (entity->body->flags & RIGID_DISABLED) != 0u;
}

/* Runs body collision for each participating, active entity on the world's list A. */
void World_CollideListA(void)
{
    Entity *entity;

    if (g_world->list_a_count == 0) {
        return;
    }
    entity = g_world->list_a;
    while (entity != NULL) {
        if (ListA_TakesPart(entity) && (entity->state_flags & ENTITY_STATE_ACTIVE) != 0u) {
            GameWorld *world = g_world;
            SpatialGrid *grid = world->mem.grid;

            grid->stamp += 1u;
            Entity_CollideBodies(entity, 0);
        }
        entity = entity->ext.a->next;
    }
}
