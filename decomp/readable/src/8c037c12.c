#include "game.h"

/* Puts the object's position at the bottom point of its collision shape, so that the shape's bottom sits at
 * `bottom`. The offset from the position to the bottom depends on the shape type. */
void Shape_SetBottom(ShapeObj *obj, Vec3 *bottom)
{
    BodyShape *shape = obj->shape;
    Vec3 *pos = &obj->xform.pos;
    Mat3 axes;
    Vec3 offset;

    if (shape->type == BODY_SHAPE_BOX) {
        /* BodyShape lacks these fields yet (see sys/s13.h). */
        Vec3 *box_center = (Vec3 *)((u8 *)shape + 0x14);
        Mat3 *box_axes = (Mat3 *)((u8 *)shape + 0x20);

        Mat3_ScaleRows(&axes, box_axes, &shape->size);
        Shape_BoxAxes(obj, &axes, 0.0f, 0.0f);

        *pos = *bottom;
        ShapeVec_SubFrom(pos, box_center);
        ShapeVec_SubFrom(pos, &axes.row[1]);
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        /* BodyShape lacks this field yet (see sys/s13.h). */
        Vec3 *center = (Vec3 *)((u8 *)shape + 0x04);

        ShapeVec_Set(&offset, 0.0f, -shape->radius, 0.0f);
        /* Rotate the offset by the object's rotation. */
        Mat3_MulVec3((Vec3 *)&offset, (const Mat3 *)obj, (const Vec3 *)&offset);

        ShapeVec_SubFrom(bottom, center);
        ShapeVec_Add(pos, bottom, &offset);
    }
}
