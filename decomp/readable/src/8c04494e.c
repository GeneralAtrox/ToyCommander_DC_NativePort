#include "game.h"

/* fcmp/gt operand under FPSCR.DN=1: a denormal counts as a zero. */
static f32 dn_cmp(f32 x)
{
    if (x != 0.0f && x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

/* Raises *value to limit when limit is greater. */
static void raise_to_limit(f32 *value, f32 limit)
{
    if (dn_cmp(limit) > dn_cmp(*value)) {
        *value = limit;
    }
}

/* Lowers *value to limit when limit is smaller. */
static void lower_to_limit(f32 *value, f32 limit)
{
    if (dn_cmp(*value) > dn_cmp(limit)) {
        *value = limit;
    }
}

/* Clamps the box to the bounds of the world's spatial grid, then gives the grid cells it covers. */
void Grid_CellsFromBox(GridRange *cells, Aabb *box)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;

    raise_to_limit(&box->min.x, grid->min.x);
    raise_to_limit(&box->min.y, grid->min.y);
    raise_to_limit(&box->min.z, grid->min.z);

    lower_to_limit(&box->max.x, grid->max.x);
    lower_to_limit(&box->max.y, grid->max.y);
    lower_to_limit(&box->max.z, grid->max.z);

    Grid_BoxToCellRange(cells, box);
}
