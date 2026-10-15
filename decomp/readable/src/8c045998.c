#include "game.h"

/* Returns 1 when the body of e overlaps the body of another entity that shares a grid cell with e. Each entity
 * in the cells is visited once per query (the grid stamp marks it). */
u32 Entity_OverlapsAnyBody(Entity *e)
{
    RigidBody *body;
    SpatialGrid *grid;
    GridRange *range;
    GridCell *cells;
    GridLink *link;
    Entity *other;
    RigidBody *otherBody;
    u32 cellsPerLayer;
    s32 x;
    s32 y;
    s32 z;

    body = e->body;
    if (body->model == NULL) {
        return 0;
    }
    if (e->grid.cells[0] == GRID_CELL_NONE) {
        return 0;
    }

    grid = g_world->mem.grid;
    grid->stamp += 1u;
    cells = grid->cells;
    cellsPerLayer = (u32)grid->dim_x * (u32)grid->dim_y;
    range = GRID_NODE_RANGE(&e->grid);

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                u32 index = (u32)z * cellsPerLayer + (u32)y * (u32)grid->dim_x + (u32)x;

                for (link = cells[index].head; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    other = link->entity;
                    if (other->grid_stamp == grid->stamp) {
                        continue;
                    }
                    other->grid_stamp = grid->stamp;
                    if (other == e) {
                        continue;
                    }
                    /* only active, non-halted entities are tested */
                    if ((other->state_flags & ENTITY_STATE_HALTED) != 0u) {
                        continue;
                    }
                    if ((other->state_flags & ENTITY_STATE_ACTIVE) == 0u) {
                        continue;
                    }
                    otherBody = other->body;
                    if (otherBody->model == NULL) {
                        continue;
                    }
                    if (RigidBody_Overlaps(body, otherBody) != 0u) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
