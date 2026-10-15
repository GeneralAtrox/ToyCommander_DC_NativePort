#include "game.h"

/* Writes the bottom point of a shape to out. Box: the box centre minus 1.1 times its second scaled axis.
 * Sphere: the down vector of length 1.1 radius, plus the sphere centre and the object's position. */
void Shape_GetBottom(const ShapeObj *obj, Vec3 *out)
{
    /* 1.0999999f is the float the original uses (bits 0x3f8ccccc); 1.1f is one bit off. */
    const BodyShape *shape = obj->shape;
    u8 kind = shape->type;

    if (kind == BODY_SHAPE_BOX) {
        const Mat3 *box_axes = (const Mat3 *)((const u8 *)shape + 0x20);
        const Vec3 *box_center = (const Vec3 *)((const u8 *)shape + 0x14);
        Mat3 axes;

        Mat3_ScaleRows(&axes, box_axes, &shape->size);
        Shape_BoxAxes(obj, &axes, 0.0f, 0.0f);
        ShapeVec_Add(out, &obj->xform.pos, box_center);
        ShapeVec_Scale(&axes.row[1], &axes.row[1], 1.0999999f);
        ShapeVec_SubFrom(out, &axes.row[1]);
    } else if (kind == BODY_SHAPE_SPHERE) {
        const Vec3 *center = (const Vec3 *)((const u8 *)shape + 0x04);
        f32 reach = shape->radius * 1.0999999f;
        Vec3 down;

        ShapeVec_Set(&down, 0.0f, -reach, 0.0f);
        Mat3_MulVec3((Vec3 *)out, (const Mat3 *)obj, (const Vec3 *)&down);
        ShapeVec_AddTo(out, center);
        ShapeVec_AddTo(out, &obj->xform.pos);
    }
}
