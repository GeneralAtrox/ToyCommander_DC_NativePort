#include "game.h"

/* Unlinks the node's owner from every grid cell in the node's range whose box it no longer overlaps. */
void GridNode_PruneEntityCells(GridNode *node)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    Entity *owner = (Entity *)node->owner;
    RigidBody *body = owner->body;
    const GridRange *range = GRID_NODE_RANGE(node);
    u32 row_stride = (u32)grid->dim_x;
    u32 slice_stride = row_stride * (u32)grid->dim_y;
    s32 x;
    s32 y;
    s32 z;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                u32 index = (u32)z * slice_stride + (u32)y * row_stride + (u32)x;
                GridCell *cell = &grid->cells[index];
                GridLink **link_ptr = &cell->head;
                GridLink *link = cell->head;

                while (link != NULL) {
                    if (link->entity == owner) {
                        if (Shape_OverlapsBody(&grid->cell_box, NULL, body) == 0) {
                            link->type = 0;
                            *link_ptr = link->next;
                            grid->link_count -= 1;
                        }
                        break;
                    }
                    link_ptr = &link->next;
                    link = link->next;
                }
            }
        }
    }
}
