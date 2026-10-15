#include "game.h"

/* The rear-bottom point of a collision shape in world space. A box gives the centre of its bottom face, moved
 * back by 0.9 of its second axis. A sphere gives the point below its centre, rotated by the object. Other shape
 * types leave *out unchanged. */
void Shape_GetRearBottom(const ShapeObj *obj, Vec3 *out)
{
    const BodyShape *shape = obj->shape;

    if (shape->type == BODY_SHAPE_BOX) {
        Mat3 axes;
        Vec3 *side;
        Vec3 *depth;

        Mat3_ScaleRows(&axes, &shape->axes, &shape->size);
        Shape_BoxAxes(obj, &axes, 0.0f, 0.0f);
        out->x = obj->xform.pos.x + shape->box_center.x;
        out->y = obj->xform.pos.y + shape->box_center.y;
        out->z = obj->xform.pos.z + shape->box_center.z;
        side = &axes.row[1];
        ShapeVec_Scale(side, side, 0.9f);
        ShapeVec_SubFrom(out, side);
        depth = &axes.row[2];
        ShapeVec_Scale(depth, depth, 1.0999999f);
        ShapeVec_SubFrom(out, depth);
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        Vec3 offset;

        /* 1.0999999f is the constant 0x3f8ccccc from the original (not 1.1f). */
        ShapeVec_Set(&offset, 0.0f, -(shape->radius * 0.9f), -(shape->radius * 1.0999999f));
        Mat3_MulVec3(out, &obj->xform.rot, &offset);
        ShapeVec_AddTo(out, &shape->center);
        ShapeVec_AddTo(out, &obj->xform.pos);
    }
}
