#include "game.h"

/* Links a light's grid node into every cell of its range (the cells[] box: min x/y/z, then max x/y/z).
 * Each cell gets a new GridLink at the head of its light list. */
void GridNode_InsertLightLinks(const s32 *cells, GridNode *node)
{
    SpatialGrid *grid;
    u32 slice_size;
    u32 index;
    s32 x;
    s32 y;
    s32 z;
    GridCell *cell;
    GridLink *link;

    grid = g_world->mem.grid;
    Mem_Copy(node->cells, cells, sizeof(GridRange));
    slice_size = (u32)grid->dim_x * (u32)grid->dim_y;

    for (z = cells[2]; z < cells[5]; z++) {
        for (y = cells[1]; y < cells[4]; y++) {
            for (x = cells[0]; x < cells[3]; x++) {
                grid->link_count += 1;
                link = Grid_AllocLink();
                index = (u32)z * slice_size + (u32)y * (u32)grid->dim_x + (u32)x;
                cell = &grid->cells[index];
                link->next = cell->lights;
                link->entity = (Entity *)node->owner;
                link->type = (s32)node->type;
                cell->lights = link;
            }
        }
    }
}
