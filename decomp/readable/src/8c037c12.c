#include "game.h"

/* Moves the shape's position so that its bottom point lands on bottom. A box is placed by its
 * scaled axes; a sphere is offset straight down by its radius, rotated with the object. */
void Shape_SetBottom(ShapeObj *obj, Vec3 *bottom)
{
    BodyShape *shape = obj->shape;
    Mat3 axes;
    Vec3 offset;

    if (shape->type == BODY_SHAPE_BOX) {
        Mat3_ScaleRows(&axes, &shape->axes, &shape->size);
        Shape_BoxAxes(obj, &axes, 0.0f, 0.0f);
        obj->xform.pos = *bottom;
        ShapeVec_SubFrom(&obj->xform.pos, &shape->box_center);
        ShapeVec_SubFrom(&obj->xform.pos, &axes.row[1]);
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        ShapeVec_Set(&offset, 0.0f, -shape->radius, 0.0f);
        Mat3_MulVec3(&offset, &obj->xform.rot, &offset);
        ShapeVec_SubFrom(bottom, &shape->center);
        ShapeVec_Add(&obj->xform.pos, bottom, &offset);
    }
}
