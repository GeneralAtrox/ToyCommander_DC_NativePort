#include "game.h"

/* Returns 1 when the point lies inside a body of an active, not halted entity linked into the point's grid cell. */
s32 Grid_PointInAnyBody(const Vec3 *p)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    GridCell *cells = grid->cells;
    s32 cell[3] = { GRID_CELL_NONE, GRID_CELL_NONE, GRID_CELL_NONE };
    u32 dim_x;
    u32 dim_y;
    u32 dim_z;
    u32 index;
    GridLink *link;

    Grid_CellOfPoint(cell, p);
    if (Grid_CellInBounds(cell) == 0) {
        return 0;
    }

    dim_x = (u32)grid->dim_x;
    dim_y = (u32)grid->dim_y;
    dim_z = (u32)grid->dim_z;
    if ((u32)cell[0] >= dim_x || (u32)cell[1] >= dim_y || (u32)cell[2] >= dim_z) {
        return 0;
    }
    index = (u32)cell[2] * dim_y * dim_x + (u32)cell[1] * dim_x + (u32)cell[0];

    for (link = cells[index].head; link != NULL; link = link->next) {
        Entity *entity;
        u32 flags;

        if (link->type != GRID_LINK_ENTITY) {
            continue;
        }
        entity = link->entity;
        flags = entity->state_flags;
        if ((flags & ENTITY_STATE_HALTED) != 0 || (flags & ENTITY_STATE_ACTIVE) == 0) {
            continue;
        }
        if (Body_ContainsPoint(entity->body, p) != 0) {
            return 1;
        }
    }
    return 0;
}
