#include "game.h"

/* Unlinks the first link of a cell's list that belongs to owner, marking it as no longer a grid entry. */
static void SpatialGrid_UnlinkOwner(SpatialGrid *grid, GridCell *cell, void *owner)
{
    GridLink **link = &cell->head;
    GridLink *entry = cell->head;

    while (entry != NULL) {
        if (entry->entity == owner) {
            entry->type = 0;
            *link = entry->next;
            grid->link_count--;
            return;
        }
        link = &entry->next;
        entry = entry->next;
    }
}

/* Removes the node's owner from every grid cell in the node's range. Does nothing when the node is not in the grid. */
void GridNode_RemoveLinks(GridNode *node)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    GridRange *range = GRID_NODE_RANGE(node);
    s32 dim_x;
    s32 dim_y;
    s32 x;
    s32 y;
    s32 z;

    if (node->cells[0] == GRID_CELL_NONE) {
        return;
    }
    dim_x = grid->dim_x;
    dim_y = grid->dim_y;
    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                s32 index = x + y * dim_x + z * dim_x * dim_y;

                SpatialGrid_UnlinkOwner(grid, &grid->cells[index], node->owner);
            }
        }
    }
}
