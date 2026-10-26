#include "game.h"

/* center += scale * axis, one component at a time (fused multiply-add, as the FPU does it). */
static void Shape_OffsetCenter(Vec3 *center, const Vec3 *axis, f32 scale)
{
    center->x = sh4_fmac(scale, axis->x, center->x);
    center->y = sh4_fmac(scale, axis->y, center->y);
    center->z = sh4_fmac(scale, axis->z, center->z);
}

/* Makes a box shape from its min corner and full edge lengths: the centre is the corner moved half an edge
 * along each axis, and the bounds are fitted from the box. */
void Shape_InitBox(ShapeBox *box, const Vec3 *corner, f32 size_x, f32 size_y, f32 size_z)
{
    BoxBody *body = &SHAPE_BODY(box)->box;
    u32 caller_r13 = sh4_r(13);
    f32 half_x = size_x * 0.5f;
    f32 half_y = size_y * 0.5f;
    f32 half_z = size_z * 0.5f;

    box->type = BODY_SHAPE_BOX;
    box->flags = 0;
    box->value_02 = 0;

    box->size.x = half_x;
    box->size.y = half_y;
    box->size.z = half_z;

    sh4_set_r(13, (u32)(uintptr_t)body);
    Mat3_SetScale(&box->axes, 1.0f);

    box->center = *corner;
    Shape_OffsetCenter(&box->center, &box->axes.row[0], half_x);
    Shape_OffsetCenter(&box->center, &box->axes.row[1], half_y);
    Shape_OffsetCenter(&box->center, &box->axes.row[2], half_z);

    /* The caller's r13 is restored before the tail call. */
    sh4_set_r(13, caller_r13);
    Shape_FitBoxBound(body);
}
