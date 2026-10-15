#include "game.h"

static f32 abs_value(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* Multiplies the axis by -1, as the original does (a multiply, not a sign flip, so denormals come out the same). */
static void negate_axis(Vec3 *axis)
{
    f32 minus_one = 1.0f;

    minus_one = -minus_one;
    axis->x = axis->x * minus_one;
    axis->y = axis->y * minus_one;
    axis->z = axis->z * minus_one;
}

/* Picks the row of axes that lies most along ref (largest |dot|), pointed the same way as ref. */
static void pick_box_axis(const Vec3 *ref, const Mat3 *axes, Vec3 *best)
{
    f32 best_dot;
    f32 candidate_dot;
    s32 i;

    *best = axes->row[0];
    best_dot = Vec3_Dot(ref, &axes->row[0]);
    for (i = 1; i < 3; i++) {
        candidate_dot = Vec3_Dot(ref, &axes->row[i]);
        if (abs_value(candidate_dot) > abs_value(best_dot)) {
            best_dot = candidate_dot;
            *best = axes->row[i];
        }
    }
    if (best_dot < 0.0f) {
        negate_axis(best);
    }
}

/* Reorders rows 1 and 2 of the box axes to match the shape's rotation rows 1 and 2. Row 0 is left unchanged. */
void Shape_BoxAxes(const ShapeObj *obj, Mat3 *axes, f32 unused_fr4, f32 unused_fr5)
{
    Mat3 shape_axes;
    Vec3 row2_best;
    Vec3 row1_best;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)(u32)(uintptr_t)Mat3_Transpose((Mat3 *)&shape_axes, (const Mat3 *)obj);
    pick_box_axis(&shape_axes.row[2], axes, &row2_best);
    pick_box_axis(&shape_axes.row[1], axes, &row1_best);
    axes->row[1] = row1_best;
    axes->row[2] = row2_best;
}
