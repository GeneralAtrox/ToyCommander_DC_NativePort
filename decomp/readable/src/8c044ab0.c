#include "game.h"

/* fabs: clears the sign bit, so -0.0f becomes +0.0f. */
static f32 AbsFloat(f32 x)
{
    union {
        u32 bits;
        f32 value;
    } v;

    v.value = x;
    v.bits &= 0x7fffffffu;
    return v.value;
}

/* Adds the cell's half-extent along an axis (sum of |half * axis| per component) to value. */
static f32 AddHalfExtent(f32 value, const Vec3 *half, const Vec3 *axis)
{
    value = value + AbsFloat(half->x * axis->x);
    value = value + AbsFloat(half->y * axis->y);
    value = value + AbsFloat(half->z * axis->z);
    return value;
}

/* As AddHalfExtent, but subtracts the extent. */
static f32 SubHalfExtent(f32 value, const Vec3 *half, const Vec3 *axis)
{
    value = value - AbsFloat(half->x * axis->x);
    value = value - AbsFloat(half->y * axis->y);
    value = value - AbsFloat(half->z * axis->z);
    return value;
}

/* value[0] is the largest view depth of the cell's box and must pass g_frustumDists[0]; value[1..4] are the
 * smallest dot products of the box with the four frustum normals and must stay below g_frustumDists[1..4]. */
static s32 CellInFrustum(const f32 *value)
{
    if (value[0] <= g_frustumDists[0]) {
        return 0;
    }
    if (g_frustumDists[1] <= value[1]) {
        return 0;
    }
    if (g_frustumDists[2] <= value[2]) {
        return 0;
    }
    if (g_frustumDists[3] <= value[3]) {
        return 0;
    }
    if (g_frustumDists[4] <= value[4]) {
        return 0;
    }
    return 1;
}

/* Walks every cell of the spatial grid and draws each one whose box is inside the view frustum. */
void Grid_VisitVisibleCells(void)
{
    SpatialGrid *grid;
    const Vec3 *axes[5]; /* axes[0]: the view direction; axes[1..4]: the frustum normals */
    Vec3 half;        /* half a cell along each axis */
    Vec3 center;      /* centre of the first cell */
    f32 zStart[5];    /* test values at the first cell of the current z slice */
    f32 yStart[5];    /* test values at the first cell of the current row */
    f32 value[5];     /* test values at the current cell */
    f32 stepX[5];     /* change of each test value from one cell to the next along x */
    f32 stepY[5];
    f32 stepZ[5];
    s32 test;
    s32 x;
    s32 y;
    s32 z;

    grid = g_world->mem.grid;
    grid->stamp++;
    Occluders_CollectVisible();

    half.x = grid->cell_len.x * 0.5f;
    half.y = grid->cell_len.y * 0.5f;
    half.z = grid->cell_len.z * 0.5f;
    center.x = grid->min.x + half.x;
    center.y = grid->min.y + half.y;
    center.z = grid->min.z + half.z;

    axes[0] = &g_viewTransform.rot.row[2];
    for (test = 1; test < 5; test++) {
        axes[test] = &g_frustumNormals[test - 1];
    }

    zStart[0] = AddHalfExtent(Vec3_Dot(&center, axes[0]), &half, axes[0]);
    for (test = 1; test < 5; test++) {
        zStart[test] = SubHalfExtent(Vec3_Dot(&center, axes[test]), &half, axes[test]);
    }

    for (test = 0; test < 5; test++) {
        stepX[test] = axes[test]->x * grid->cell_len.x;
        stepY[test] = axes[test]->y * grid->cell_len.y;
        stepZ[test] = axes[test]->z * grid->cell_len.z;
    }

    for (z = 0; z < grid->dim_z; z++) {
        for (test = 0; test < 5; test++) {
            yStart[test] = zStart[test];
        }
        for (y = 0; y < grid->dim_y; y++) {
            for (test = 0; test < 5; test++) {
                value[test] = yStart[test];
            }
            for (x = 0; x < grid->dim_x; x++) {
                if (CellInFrustum(value)) {
                    Grid_DrawCell(x, y, z);
                }
                for (test = 0; test < 5; test++) {
                    value[test] = value[test] + stepX[test];
                }
            }
            for (test = 0; test < 5; test++) {
                yStart[test] = yStart[test] + stepY[test];
            }
        }
        for (test = 0; test < 5; test++) {
            zStart[test] = zStart[test] + stepZ[test];
        }
    }
}
