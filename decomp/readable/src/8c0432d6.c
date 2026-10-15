#include "game.h"

/* Allocates the current world's spatial grid storage of `size` bytes. Returns size, or 0 if the allocation
 * failed. */
u32 World_InitGrid(u32 size)
{
    GameWorld *world;
    SpatialGrid *grid;

    world = g_world;
    grid = Mem_AllocAligned(size);
    WORLD_GRID(world) = grid;

    /* g_world is read again after the allocation, as the original does. */
    world = g_world;
    if (WORLD_GRID(world) == NULL) {
        return 0;
    }
    WORLD_MEMORY(world)->grid_size = size;
    return size;
}
