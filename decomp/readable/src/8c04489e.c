#include "game.h"

/* Returns 1 when the cell (x, y, z) lies inside the spatial grid of the current world, 0 otherwise. */
s32 Grid_CellInBounds(const s32 *cell)
{
    SpatialGrid *grid = g_world->mem.grid;
    s32 x = cell[0];
    s32 y = cell[1];
    s32 z = cell[2];

    if (x < 0 || x >= grid->dim_x) {
        return 0;
    }
    if (y < 0 || y >= grid->dim_y) {
        return 0;
    }
    if (z < 0 || z >= grid->dim_z) {
        return 0;
    }
    return 1;
}
