#include "game.h"

/* Removes the occluder link of owner from one grid cell's occluder list, if the cell has one. */
static void RemoveOccluderLinkFromCell(GridCell *cell, void *owner, SpatialGrid *grid)
{
    GridLink **link_slot = &cell->occluders;
    GridLink *link = cell->occluders;

    while (link != NULL) {
        if ((void *)link->entity == owner) {
            link->type = 0;
            *link_slot = link->next;
            grid->link_count--;
            return;
        }
        link_slot = &link->next;
        link = link->next;
    }
}

/* Unlinks a grid node's occluder from every grid cell its range covers. Nodes outside the grid are skipped. */
void GridNode_RemoveOccluderLinks(GridNode *node)
{
    GridRange *range;
    SpatialGrid *grid;
    GridCell *cells;
    s32 row_stride;
    s32 slice_stride;
    s32 x;
    s32 y;
    s32 z;

    range = GRID_NODE_RANGE(node);
    if (range->min_x == GRID_CELL_NONE) {
        return;
    }

    grid = g_world->mem.grid;
    cells = grid->cells;
    row_stride = grid->dim_x;
    slice_stride = grid->dim_x * grid->dim_y;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                s32 index = x + y * row_stride + z * slice_stride;

                RemoveOccluderLinkFromCell(&cells[index], node->owner, grid);
            }
        }
    }
}
