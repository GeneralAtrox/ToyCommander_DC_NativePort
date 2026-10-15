#include "game.h"

/* Sets up the current world's spatial grid from its level description: copies the bounds and cell sizes, lays
 * out the cell array and the link pool that follows it, and clears both. */
void Grid_Init(void)
{
    GameWorld *world = g_world;
    GridDesc *desc = WORLD_GRID_DESC(world);
    SpatialGrid *grid = world->mem.grid;
    Vec3 origin = { 0.0f, 0.0f, 0.0f };
    u32 cellCount;
    u32 cellBytes;
    GridLink *pool;
    u32 remaining;
    u32 poolCount;

    grid->min = desc->min;
    grid->max = desc->max;
    grid->cell_len = desc->cell_len;
    grid->cell_size = desc->cell_size;
    grid->dim_x = desc->dim_x;
    grid->dim_y = desc->dim_y;
    grid->dim_z = desc->dim_z;

    /* The cell box: a box at the origin, sized by one cell. */
    Shape_InitBox((ShapeBox *)&grid->cell_box, &origin, grid->cell_len.x, grid->cell_len.y, grid->cell_len.z);

    grid->stamp = 0;
    grid->unknown_04 = 0;
    grid->frame = 0;
    grid->link_count = 0;

    /* The link pool starts right after the cells. */
    cellCount = (u32)grid->dim_x * (u32)grid->dim_y * (u32)grid->dim_z;
    cellBytes = cellCount * (u32)sizeof(GridCell);
    pool = (GridLink *)((u8 *)grid->cells + cellBytes);
    GRID_LINK_POOL(grid) = pool;
    GRID_LINK_POOL_CURSOR(grid) = pool;

    /* As many links as fit in the rest of the grid's memory. */
    remaining = (u32)(uintptr_t)grid + world->mem.grid_size - (u32)(uintptr_t)pool;
    poolCount = Shc_DivU32((u32)sizeof(GridLink), remaining);
    GRID_LINK_POOL_CAPACITY(grid) = (s32)poolCount;
    GRID_LINK_POOL_END(grid) = pool + poolCount;

    Mem_Zero(grid->cells, cellBytes);
    Mem_Zero(pool, poolCount * (u32)sizeof(GridLink));
}
