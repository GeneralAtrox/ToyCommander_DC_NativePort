#include "game.h"

/* Unlinks the first light link of the cell that belongs to owner. */
static void GridCell_RemoveLightLink(SpatialGrid *grid, GridCell *cell, void *owner)
{
    GridLink *link;
    GridLink **prev;

    prev = &cell->lights;
    link = cell->lights;
    while (link != NULL) {
        if (link->entity == owner) {
            link->type = 0;
            *prev = link->next;
            grid->link_count--;
            return;
        }
        prev = &link->next;
        link = link->next;
    }
}

/* Removes the node's owner from the light lists of every grid cell the node covers. */
void GridNode_RemoveLightLinks(GridNode *node)
{
    GameWorld *world;
    SpatialGrid *grid;
    GridRange *range;
    GridCell *cell;
    s32 x;
    s32 y;
    s32 z;

    world = g_world;
    grid = world->mem.grid;
    range = GRID_NODE_RANGE(node);
    if (range->min_x == GRID_CELL_NONE) {
        return;
    }
    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                cell = grid->cells + x + y * grid->dim_x + z * grid->dim_x * grid->dim_y;
                GridCell_RemoveLightLink(grid, cell, node->owner);
            }
        }
    }
}
