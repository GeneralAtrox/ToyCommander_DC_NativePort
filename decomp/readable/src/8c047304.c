#include "game.h"

/* True when the box overlaps the grid's bounds. */
static s32 Box_OverlapsGrid(const Aabb *box, const SpatialGrid *grid)
{
    return grid->max.x > box->min.x && grid->max.y > box->min.y && grid->max.z > box->min.z
        && box->max.x > grid->min.x && box->max.y > grid->min.y && box->max.z > grid->min.z;
}

/* A body that can block a shape: an active, unhalted, blocking entity of a kind that sets flags. */
static s32 Entity_IsGridBlocker(const Entity *entity)
{
    u32 flags;

    if (entity->desc->kind < ENTITY_KIND_MIN_FLAGS) {
        return 0;
    }
    flags = entity->state_flags;
    return (flags & ENTITY_STATE_HALTED) == 0
        && (flags & ENTITY_STATE_BLOCKING) != 0
        && (flags & ENTITY_STATE_ACTIVE) != 0;
}

/* Returns 1 when the shape overlaps a blocker in a grid cell that its bounding box covers. Each entity is
 * tested at most once per query: grid_stamp records the query that last visited it. */
s32 Grid_ShapeHitsBlocker(const BodyShape *shape)
{
    Vec3 offset;
    Aabb box;
    GridRange cells;
    SpatialGrid *grid;
    GridLink *link;
    Entity *entity;
    u32 index;
    s32 x;
    s32 y;
    s32 z;

    Vec3_Splat(&offset, 0.0f);
    Shape_GetBounds(shape, &offset, &box);

    grid = g_world->mem.grid;
    if (!Box_OverlapsGrid(&box, grid)) {
        return 0;
    }

    Grid_CellsFromBox(&cells, &box);
    if (cells.min_x == cells.max_x) {
        return 0;
    }
    if (cells.min_y == cells.max_y) {
        return 0;
    }
    if (cells.min_z == cells.max_z) {
        return 0;
    }

    Grid_NewQuery();

    for (z = cells.min_z; z < cells.max_z; z++) {
        for (y = cells.min_y; y < cells.max_y; y++) {
            for (x = cells.min_x; x < cells.max_x; x++) {
                index = ((u32)z * (u32)grid->dim_y + (u32)y) * (u32)grid->dim_x + (u32)x;
                for (link = grid->cells[index].head; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    entity = link->entity;
                    if (entity->grid_stamp != grid->stamp) {
                        entity->grid_stamp = grid->stamp;
                        if (Entity_IsGridBlocker(entity)
                            && Shape_OverlapsBody(shape, &offset, entity->body) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}
