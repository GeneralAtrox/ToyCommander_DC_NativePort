#include "game.h"

/* Removes the owner's link from one grid cell when the cell's box no longer overlaps the owner's body. Only the
 * first link to the owner in the cell is tested. */
static void PruneCellOwnerLink(SpatialGrid *grid, GridCell *cell, Entity *owner, RigidBody *body, Vec3 *corner)
{
    GridLink **link_slot = &cell->head;
    GridLink *link = cell->head;

    while (link != NULL) {
        if (link->entity == owner) {
            if (Shape_OverlapsBody(&grid->cell_box, corner, body) == 0) {
                link->type = 0;
                *link_slot = link->next;
                grid->link_count--;
            }
            return;
        }
        link_slot = &link->next;
        link = link->next;
    }
}

/* Visits every grid cell in the node's range and drops the owner's link from the cells its body no longer
 * overlaps. corner is the min corner of the cell being visited, built by adding the cell size as it walks. */
void GridNode_PruneEntityCells(GridNode *node)
{
    SpatialGrid *grid = g_world->mem.grid;
    GridRange *range = GRID_NODE_RANGE(node);
    Entity *owner = (Entity *)node->owner;
    RigidBody *body = owner->body;
    s32 layer_size = grid->dim_x * grid->dim_y;
    s32 layer_index;
    s32 row_index;
    s32 x;
    s32 y;
    s32 z;
    f32 x_origin;
    f32 y_origin;
    Vec3 corner;

    x_origin = sh4_fmac(grid->cell_len.x, (f32)range->min_x, grid->min.x);
    y_origin = sh4_fmac(grid->cell_len.y, (f32)range->min_y, grid->min.y);
    corner.z = sh4_fmac(grid->cell_len.z, (f32)range->min_z, grid->min.z);

    layer_index = layer_size * range->min_z;
    for (z = range->min_z; z < range->max_z; z++) {
        corner.y = y_origin;
        row_index = grid->dim_x * range->min_y;
        for (y = range->min_y; y < range->max_y; y++) {
            corner.x = x_origin;
            for (x = range->min_x; x < range->max_x; x++) {
                PruneCellOwnerLink(grid, &grid->cells[layer_index + row_index + x], owner, body, &corner);
                corner.x += grid->cell_len.x;
            }
            corner.y += grid->cell_len.y;
            row_index += grid->dim_x;
        }
        corner.z += grid->cell_len.z;
        layer_index += layer_size;
    }
}
