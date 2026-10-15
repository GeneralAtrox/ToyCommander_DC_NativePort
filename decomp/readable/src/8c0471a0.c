#include "game.h"

/* Whether p is inside a body of another active entity that stands in the grid cell of p. Damageable entities
 * count only when their body is held. */
s32 Grid_PointOnGround(Entity *self, const Vec3 *p)
{
    SpatialGrid *grid;
    s32 cell[3] = {0, 0, 0};
    s32 cell_index;
    GridLink *link;
    Entity *other;
    u32 flags;

    Grid_CellOfPoint(cell, p);
    if (Grid_CellInBounds(cell) == 0) {
        return 0;
    }

    grid = g_world->mem.grid;
    cell_index = (cell[2] * grid->dim_y + cell[1]) * grid->dim_x + cell[0];
    for (link = grid->cells[cell_index].head; link != NULL; link = link->next) {
        if (link->type != GRID_LINK_ENTITY) {
            continue;
        }
        other = link->entity;
        if (other == self) {
            continue;
        }
        flags = other->state_flags;
        if ((flags & ENTITY_STATE_HALTED) != 0) {
            continue;
        }
        if ((flags & ENTITY_STATE_ACTIVE) == 0) {
            continue;
        }
        if ((flags & ENTITY_STATE_DAMAGEABLE) != 0) {
            if ((other->body->flags & RIGID_HELD) == 0) {
                continue;
            }
        }
        if (Body_ContainsPoint(other->body, p) == 0) {
            continue;
        }
        return 1;
    }
    return 0;
}
