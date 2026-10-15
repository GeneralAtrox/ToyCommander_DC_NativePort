#include "game.h"

/* Writes the grid cell (x, y, z) that contains point p: p is moved to grid space (minus the grid minimum, times the
 * cells per unit), floored, and each axis is truncated to an integer. */
void Grid_CellOfPoint(s32 *out_cell, const Vec3 *p)
{
    SpatialGrid *grid = g_world->mem.grid;
    Vec3 cell_pos = {0.0f, 0.0f, 0.0f};

    VecAcc_Load(p);
    VecAcc_Sub(&grid->min);
    VecAcc_Mul(&grid->cell_size);
    VecAcc_Floor();
    VecAcc_Store(&cell_pos);

    out_cell[0] = sh4_ftrc(cell_pos.x);
    out_cell[1] = sh4_ftrc(cell_pos.y);
    out_cell[2] = sh4_ftrc(cell_pos.z);
}
