#include "game.h"

/* Pushes an occluder link for node onto the front of a grid cell's occluder list. */
static void GridCell_PushOccluder(GridCell *cell, GridNode *node)
{
    GridLink *link = Grid_AllocLink();

    link->next = cell->occluders;
    link->entity = node->owner;
    link->type = (s32)node->type;
    cell->occluders = link;
}

/* Copies the grid range into the node, then links the node into every cell of that range (min inclusive,
 * max exclusive). */
void GridNode_InsertOccluderLinks(const s32 *cells, GridNode *node)
{
    GameWorld *world;
    SpatialGrid *grid;
    const GridRange *range;
    u32 dimX;
    u32 planeSize;
    s32 cellX;
    s32 cellY;
    s32 cellZ;
    u32 cellIndex;

    world = g_world;
    grid = world->mem.grid;
    Mem_Copy(node->cells, cells, (u32)sizeof(node->cells));

    range = (const GridRange *)cells;
    dimX = (u32)grid->dim_x;
    planeSize = dimX * (u32)grid->dim_y;

    for (cellZ = range->min_z; cellZ < range->max_z; cellZ++) {
        for (cellY = range->min_y; cellY < range->max_y; cellY++) {
            for (cellX = range->min_x; cellX < range->max_x; cellX++) {
                cellIndex = (u32)cellX + (u32)cellY * dimX + (u32)cellZ * planeSize;
                grid->link_count += 1;
                GridCell_PushOccluder(&grid->cells[cellIndex], node);
            }
        }
    }
}
