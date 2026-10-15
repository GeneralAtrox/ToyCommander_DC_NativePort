#include "game.h"

/* Returns 1 when the entity's body is inside zone zone_id. Searches the grid cells the entity occupies for zone
 * links; each grid object is visited once per query (grid->stamp). */
s32 Entity_IsInZone(Entity *e, s32 zone_id)
{
    RigidBody *body = e->body;
    GridRange *range = GRID_NODE_RANGE(&e->grid);
    SpatialGrid *grid;
    GridCell *cell;
    GridLink *link;
    GridObject *obj;
    Zone *zone;
    u32 slice;
    u32 index;
    s32 x;
    s32 y;
    s32 z;

    if (body->model == NULL) {
        return 0;
    }
    if (range->min_x == GRID_CELL_NONE) {
        return 0;
    }

    grid = g_world->mem.grid;
    if (range->min_x >= grid->dim_x || range->min_y >= grid->dim_y || range->min_z >= grid->dim_z ||
        range->max_x > grid->dim_x || range->max_y > grid->dim_y || range->max_z > grid->dim_z) {
        return 0;
    }

    if (GridRange_IsOffGrid2(range) != 0) {
        return 0;
    }

    grid->stamp++;
    slice = (u32)grid->dim_x * (u32)grid->dim_y;
    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                index = (u32)z * slice + (u32)y * (u32)grid->dim_x + (u32)x;
                cell = &grid->cells[index];
                /* Zone links are in the cell's second list (GridCell word 0x04). */
                for (link = cell->occluders; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ZONE) {
                        continue;
                    }
                    obj = (GridObject *)link->entity;
                    /* GridObject word 0x00: the stamp of the last query that visited it. */
                    if (obj->unknown_00 == grid->stamp) {
                        continue;
                    }
                    obj->unknown_00 = grid->stamp;
                    zone = obj->zone;
                    if (zone->id != zone_id) {
                        continue;
                    }
                    if (Zone_ContainsPoint(&body->xform.pos, zone) != 0) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}
