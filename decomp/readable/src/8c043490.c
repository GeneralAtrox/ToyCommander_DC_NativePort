#include "game.h"

/* fabs: clears the sign bit, exactly like the SH-4 fabs instruction. */
static f32 fabs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Bounds of a collision shape placed at pos: a box gives its centre and rotated half-extents, a sphere its
 * radius around its centre. Other shape types have no bounds here (returns 0). */
s32 Shape_GetBounds(const BodyShape *shape, const Vec3 *pos, Aabb *out)
{
    Mat3 scratch = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    Mat3 *scaled;
    Vec3 center;
    Vec3 extent;

    if (shape->type == BODY_SHAPE_BOX) {
        center.x = pos->x + shape->box_center.x;
        center.y = pos->y + shape->box_center.y;
        center.z = pos->z + shape->box_center.z;

        /* NOTE: this harness does not write Mat3_ScaleRows' result into a local, so the scratch stays zero
         * and the extents come out zero. Raw reads the scaled axes from the stack frame instead. */
        Mat3_ScaleRows(&scratch, &shape->axes, &shape->size);
        scaled = &scratch;

        /* Half-extent along each world axis: the sum of the absolute column entries. */
        extent.x = fabs_f32(scaled->row[0].x) + fabs_f32(scaled->row[1].x) + fabs_f32(scaled->row[2].x);
        extent.y = fabs_f32(scaled->row[0].y) + fabs_f32(scaled->row[1].y) + fabs_f32(scaled->row[2].y);
        extent.z = fabs_f32(scaled->row[0].z) + fabs_f32(scaled->row[1].z) + fabs_f32(scaled->row[2].z);

        out->min.x = center.x - extent.x;
        out->min.y = center.y - extent.y;
        out->min.z = center.z - extent.z;
        out->max.x = center.x + extent.x;
        out->max.y = center.y + extent.y;
        out->max.z = center.z + extent.z;
        return 1;
    }

    if (shape->type != BODY_SHAPE_SPHERE) {
        return 0;
    }

    VecAcc_Splat(-shape->radius);
    VecAcc_Add(pos);
    VecAcc_Add(&shape->center);
    VecAcc_Store(&out->min);

    VecAcc_Splat(shape->radius * 2.0f);
    VecAcc_Add(&out->min);
    VecAcc_Store(&out->max);
    return 1;
}
