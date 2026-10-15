#include "game.h"

/* Converts a world-space box to the range of grid cells it covers: the box is moved to grid space (relative to the
 * grid's min corner, scaled by its cells per unit), the max corner is rounded up, and both corners are truncated
 * to integer cell indices. */
void Grid_BoxToCellRange(GridRange *out, Aabb *box)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;

    VecAcc_Load(&box->min);
    VecAcc_Sub(&grid->min);
    VecAcc_Mul(&grid->cell_size);
    VecAcc_Floor();
    VecAcc_Store(&box->min);

    VecAcc_Load(&box->max);
    VecAcc_Sub(&grid->min);
    VecAcc_Mul(&grid->cell_size);
    VecAcc_Store(&box->max);

    box->max.x = ceilf(box->max.x);
    box->max.y = ceilf(box->max.y);
    box->max.z = ceilf(box->max.z);

    out->min_x = sh4_ftrc(box->min.x);
    out->min_y = sh4_ftrc(box->min.y);
    out->min_z = sh4_ftrc(box->min.z);
    out->max_x = sh4_ftrc(box->max.x);
    out->max_y = sh4_ftrc(box->max.y);
    out->max_z = sh4_ftrc(box->max.z);
}
