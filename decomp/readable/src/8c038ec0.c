#include "game.h"

/* Adds an occluder to the front of a grid cell's occluder list. */
static void LinkOccluderToCell(SpatialGrid *grid, GridCell *cell, Occluder *occluder)
{
    GridLink *link;

    grid->link_count++;
    link = Grid_AllocLink();
    link->next = cell->occluders;
    link->entity = (Entity *)occluder; /* the occluder itself, not an entity */
    link->type = 8; /* occluder link */
    cell->occluders = link;
}

/* Fills every grid cell's occluder list from the world's cell stream: one byte per cell, x fastest. 0xff links
 * every occluder; any other byte is a count n followed by n occluder indexes. */
void Grid_LinkOccluders(void)
{
    GameWorld *world = g_world;
    const u8 *stream = WORLD_OCCLUDER_CELLS(world);
    SpatialGrid *grid = world->mem.grid;
    Occluder *occluders = world->mem.occluders;
    s32 dim_x = grid->dim_x;
    s32 dim_y = grid->dim_y;
    s32 dim_z = grid->dim_z;
    s32 x;
    s32 y;
    s32 z;
    s32 cell_index;
    s32 i;
    s32 occluder_count;
    u8 entry;
    GridCell *cell;

    for (z = 0; z < dim_z; z++) {
        for (y = 0; y < dim_y; y++) {
            for (x = 0; x < dim_x; x++) {
                cell_index = (z * dim_y + y) * dim_x + x;
                cell = &grid->cells[cell_index];
                entry = *stream;
                stream++;
                if (entry == GRID_OCCLUDER_CELL_ALL) {
                    occluder_count = WORLD_GRID_DESC(world)->occluder_count;
                    for (i = 0; i < occluder_count; i++) {
                        LinkOccluderToCell(grid, cell, occluders + i);
                    }
                } else {
                    for (i = 0; i < entry; i++) {
                        LinkOccluderToCell(grid, cell, occluders + *stream);
                        stream++;
                    }
                }
            }
        }
    }
}
