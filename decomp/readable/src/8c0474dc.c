#include "game.h"

/* Wakes the entities in the grid cells that the node's range covers. Each entity is handled once per grid stamp. */
void GridNode_WakeEntities(const GridNode *node)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    const GridRange *range = GRID_NODE_RANGE(node);
    s32 sliceSize = grid->dim_x * grid->dim_y;
    s32 z;
    s32 y;
    s32 x;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                GridLink *link = grid->cells[x + y * grid->dim_x + z * sliceSize].head;

                for (; link != NULL; link = link->next) {
                    Entity *entity;

                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    entity = link->entity;
                    if (entity->grid_stamp == grid->stamp) {
                        continue;
                    }
                    entity->grid_stamp = grid->stamp;
                    entity->event_flags |= ENTITY_EVENT_WOKEN;
                    if ((entity->state_flags & ENTITY_STATE_FLAG_800000) != 0u) {
                        entity->state_flags &= ~ENTITY_STATE_FLAG_1000000;
                    }
                }
            }
        }
    }
}
