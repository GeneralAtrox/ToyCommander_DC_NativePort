#include "game.h"

/* Component of a vector by axis index: 0 = x, 1 = y, 2 = z. */
static f32 axis_value(const Vec3 *v, s32 axis)
{
    if (axis == 0) {
        return v->x;
    }
    if (axis == 1) {
        return v->y;
    }
    return v->z;
}

/* True while all three cell indices are inside the grid. */
static int cell_in_grid(const s32 *cell, s32 dim_x, s32 dim_y, s32 dim_z)
{
    return cell[0] >= 0 && cell[1] >= 0 && cell[2] >= 0 &&
           cell[0] < dim_x && cell[1] < dim_y && cell[2] < dim_z;
}

/* Walks the grid cells crossed by the ray origin + t * dir (t up to max_dist), nearest first, calling visit on
 * each. Stops when visit returns 0, at the cell of the far end, or when the walk leaves the grid.
 * The axis with the largest component of dir (in cell units) is the major axis: the walk steps it once per
 * unit of t. For the two other axes, t_max is the distance to their next cell boundary, measured from the
 * major axis's next boundary, and t_delta the distance between their boundaries. */
void Grid_WalkRayCells(const Vec3 *grid_min, const Vec3 *cells_per_unit, s32 dim_x, s32 dim_y, f32 origin_x, f32 origin_y, f32 origin_z, f32 dir_x, f32 dir_y, f32 dir_z, s32 dim_z, GridCellFn visit, GridQuery *q, f32 max_dist)
{
    Vec3 origin;
    Vec3 dir;
    Vec3 scratch;
    s32 end_cell[3];
    s32 cell[3];
    s32 axis[3];
    s32 step[3];
    f32 dist[3];
    f32 t_delta[3];
    f32 t_max[3];
    s32 rank;
    f32 floor_value;
    f32 visit_a;
    f32 visit_b;

    origin.x = origin_x;
    origin.y = origin_y;
    origin.z = origin_z;
    dir.x = dir_x;
    dir.y = dir_y;
    dir.z = dir_z;

    /* the cell of the far end of the ray */
    VecAcc_Load(&dir);
    VecAcc_Scale(max_dist);
    VecAcc_Add(&origin);
    VecAcc_Sub(grid_min);
    VecAcc_Mul(cells_per_unit);
    VecAcc_Floor();
    end_cell[0] = sh4_ftrc(sh4_fr(VACC_X));
    end_cell[1] = sh4_ftrc(sh4_fr(VACC_Y));
    end_cell[2] = sh4_ftrc(sh4_fr(VACC_Z));

    /* direction in cell units, normalised (kept in dir), and its absolute value (in scratch) */
    VecAcc_Load(&dir);
    VecAcc_Mul(cells_per_unit);
    VecAcc_Normalize();
    VecAcc_Store(&dir);
    VecAcc_Abs();
    VecAcc_Store(&scratch);

    /* rank 0 is the major axis (largest |dir|); ranks 1 and 2 are the others */
    axis[0] = 0;
    axis[1] = 1;
    axis[2] = 2;
    if (scratch.y > scratch.x) {
        axis[0] = 1;
        axis[1] = 0;
    }
    if (scratch.z > axis_value(&scratch, axis[0])) {
        axis[2] = axis[0];
        axis[0] = 2;
    }

    /* how often a minor axis crosses a boundary per major step; an axis that barely moves never does */
    for (rank = 1; rank < 3; rank++) {
        f32 abs_value = axis_value(&scratch, axis[rank]);

        if (abs_value > 1e-20f) {
            t_delta[rank] = axis_value(&scratch, axis[0]) / abs_value;
            t_max[rank] = 0.0f;
        } else {
            t_delta[rank] = 0.0f;
            t_max[rank] = g_floatMax;
        }
    }

    /* the start cell, and the fractional part of the start position (kept in scratch) */
    VecAcc_Load(&origin);
    VecAcc_Sub(grid_min);
    VecAcc_Mul(cells_per_unit);
    floor_value = floorf(sh4_fr(VACC_X));
    scratch.x = floor_value;
    cell[0] = sh4_ftrc(floor_value);
    floor_value = floorf(sh4_fr(VACC_Y));
    scratch.y = floor_value;
    cell[1] = sh4_ftrc(floor_value);
    floor_value = floorf(sh4_fr(VACC_Z));
    scratch.z = floor_value;
    cell[2] = sh4_ftrc(floor_value);
    VecAcc_Sub(&scratch);
    VecAcc_Store(&scratch);

    /* per rank: the step direction, and the distance to the first boundary along that axis */
    for (rank = 0; rank < 3; rank++) {
        f32 dir_value = axis_value(&dir, axis[rank]);
        f32 frac_value = axis_value(&scratch, axis[rank]);

        if (dir_value < 0.0f) {
            step[rank] = -1;
            dist[rank] = frac_value;
        } else {
            step[rank] = 1;
            dist[rank] = 1.0f - frac_value;
        }
    }

    /* distance from each minor axis's first boundary to the major axis's first boundary */
    for (rank = 1; rank < 3; rank++) {
        if (t_max[rank] != g_floatMax) {
            t_max[rank] = t_delta[rank] * dist[rank] - dist[0];
        }
    }

    /* the callback also receives two floats: the first call gets dist[0] and dist[2], later ones t_delta[2] and t_delta[1] */
    visit_a = dist[0];
    visit_b = dist[2];
    while (cell_in_grid(cell, dim_x, dim_y, dim_z)) {
        if (((s32 (*)(s32, s32, s32, GridQuery *, f32, f32))visit)(cell[0], cell[1], cell[2], q, visit_a, visit_b) == 0) {
            return;
        }
        if (cell[0] == end_cell[0] && cell[1] == end_cell[1] && cell[2] == end_cell[2]) {
            return;
        }
        visit_a = t_delta[2];
        visit_b = t_delta[1];

        /* the next boundary: a minor axis if one comes before the major axis's */
        if (t_max[1] < 0.0f || t_max[2] < 0.0f) {
            rank = (t_max[2] > t_max[1]) ? 1 : 2;
            cell[axis[rank]] += step[rank];
            t_max[rank] += t_delta[rank];
        } else {
            cell[axis[0]] += step[0];
            t_max[1] -= 1.0f;
            t_max[2] -= 1.0f;
        }
    }
}
