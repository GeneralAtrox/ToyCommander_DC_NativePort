#include "game.h"

/* Frees the current world's spatial grid, if it has one. Returns 1 when a grid was freed, else 0. */
u32 World_FreeGrid(void)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;

    if (grid == NULL) {
        return 0;
    }
    Mem_FreeAligned(grid);
    g_world->mem.grid_size = 0;
    return 1;
}
