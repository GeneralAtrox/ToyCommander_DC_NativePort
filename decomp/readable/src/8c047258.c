#include "game.h"

/* Returns 1 when the point lies inside a body of an active, not halted entity linked into the point's grid cell. */
s32 Grid_PointInAnyBody(const Vec3 *p)
{
    struct {
        GridCell *cells;
        s32 cell[3];
    } frame;
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    u32 dim_x;
    u32 dim_y;
    u32 index;
    GridLink *link;

    frame.cells = grid->cells;
    Grid_CellOfPoint(frame.cell, p);
    if (Grid_CellInBounds(frame.cell) == 0) {
        return 0;
    }

    dim_x = (u32)grid->dim_x;
    dim_y = (u32)grid->dim_y;
    index = (u32)frame.cell[2] * dim_y * dim_x + (u32)frame.cell[1] * dim_x + (u32)frame.cell[0];

    for (link = frame.cells[index].head; link != NULL; link = link->next) {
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
