#include "game.h"

/* Copy a to b. The x and y are read before they are written, as the original does. */
static void copy_vec3(Vec3 *dst, const Vec3 *src)
{
    f32 x = src->x;
    f32 y = src->y;
    dst->x = x;
    dst->y = y;
    dst->z = src->z;
}

/* Take the x and z of offset off dst (the y is left alone). */
static void subtract_xz(Vec3 *dst, const Vec3 *offset)
{
    dst->x = dst->x - offset->x;
    dst->z = dst->z - offset->z;
}

/* Moves the bottom point a by the shape's offset (box or sphere), copies it to b, and sets the object's
 * position to a minus that offset. Other shape types leave everything unchanged. */
void Shape_ApplyBottomOffset(ShapeObj *obj, Vec3 *a, Vec3 *b)
{
    BodyShape *shape = obj->shape;
    /* BodyShape fields that s29.h does not declare yet (see s13.h): centre 0x04, box_centre 0x14, box_axes 0x20. */
    Vec3 *centre = (Vec3 *)((u8 *)shape + 0x04u);
    Vec3 *box_centre = (Vec3 *)((u8 *)shape + 0x14u);
    Mat3 *box_axes = (Mat3 *)((u8 *)shape + 0x20u);
    /* Stack scratch: the radius, then the frame matrix whose rows are used below. */
    struct {
        f32 radius;
        Mat3 frame;
    } scratch;
    Vec3 *axis_y = &scratch.frame.row[1];
    Vec3 *bottom_offset = &scratch.frame.row[2];

    if (shape->type == BODY_SHAPE_BOX) {
        Mat3_ScaleRows(&scratch.frame, box_axes, &shape->size);
        Shape_BoxAxes(obj, &scratch.frame, 0.0f, 0.0f);
        copy_vec3(b, a);
        subtract_xz(b, box_centre);
        ShapeVec_SubFrom(b, bottom_offset);
        ShapeVec_SubFrom(a, box_centre);
        ShapeVec_AddTo(a, axis_y);
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        f32 radius = shape->radius;
        scratch.radius = radius;
        ShapeVec_Set(bottom_offset, 0.0f, -radius, radius);
        Mat3_MulVec3((Vec3 *)bottom_offset, (const Mat3 *)obj, (const Vec3 *)bottom_offset);
        copy_vec3(b, a);
        subtract_xz(b, centre);
        ShapeVec_SubFrom(a, centre);
    } else {
        return;
    }
    ShapeVec_Sub(&obj->xform.pos, a, bottom_offset);
}
