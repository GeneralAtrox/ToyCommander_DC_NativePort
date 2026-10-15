#include "game.h"

/* Stores the node's cell range and links the node into every cell of that range. Each cell gets a new GridLink
 * at the head of its list; the grid counts every link it makes. */
void GridNode_InsertLinks(const s32 *cells, GridNode *node)
{
    SpatialGrid *grid;
    GridCell *grid_cells;
    u32 plane_size;
    u32 z_offset;
    u32 row_offset;
    u32 index;
    s32 x;
    s32 y;
    s32 z;
    GridLink *link;

    grid = g_world->mem.grid;
    grid_cells = grid->cells;

    Mem_Copy(node->cells, cells, sizeof(node->cells));

    plane_size = (u32)grid->dim_x * (u32)grid->dim_y;

    for (z = cells[2]; z < cells[5]; z++) {
        z_offset = (u32)z * plane_size;
        for (y = cells[1]; y < cells[4]; y++) {
            row_offset = (u32)y * (u32)grid->dim_x;
            for (x = cells[0]; x < cells[3]; x++) {
                grid->link_count++;
                index = z_offset + row_offset + (u32)x;
                link = Grid_AllocLink();
                link->next = grid_cells[index].head;
                link->entity = (Entity *)node->owner;
                link->type = (s32)node->type;
                grid_cells[index].head = link;
            }
        }
    }
}
