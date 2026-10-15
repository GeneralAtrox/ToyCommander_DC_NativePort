#include "game.h"

/* Whether p lies inside the body of another active, unhalted entity that has a grid link in the cell of p. */
s32 Grid_PointInOtherBody(Entity *self, const Vec3 *p)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    s32 cell[3] = { 0, 0, 0 };
    s32 index;
    GridLink *link;

    Grid_CellOfPoint(cell, p);
    if (Grid_CellInBounds(cell) == 0) {
        return 0;
    }

    index = cell[0] + grid->dim_x * (cell[1] + grid->dim_y * cell[2]);
    for (link = grid->cells[index].head; link != NULL; link = link->next) {
        Entity *other;

        if (link->type != GRID_LINK_ENTITY) {
            continue;
        }
        other = link->entity;
        if (other == self) {
            continue;
        }
        if ((other->state_flags & ENTITY_STATE_HALTED) != 0) {
            continue;
        }
        if ((other->state_flags & ENTITY_STATE_ACTIVE) == 0) {
            continue;
        }
        if (Body_ContainsPoint(other->body, p) != 0) {
            return 1;
        }
    }
    return 0;
}
