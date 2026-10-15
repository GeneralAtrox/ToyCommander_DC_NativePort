#include "game.h"

/* Tests whether p lies inside shape: its bounding sphere first, then the exact test for the shape's type. */
u32 Shape_ContainsPoint(const Vec3 *p, const Vec3 *origin, const BodyShape *shape)
{
    const ShapeBody *body = SHAPE_BODY(shape);

    if (Shape_BoundContainsPoint(p, origin, &body->bound) == 0) {
        return 0;
    }

    if (shape->type == BODY_SHAPE_BOX) {
        return Shape_BoxContainsPoint(p, origin, &body->box);
    }
    if (shape->type == BODY_SHAPE_SPHERE) {
        return 1;
    }
    if (shape->type == BODY_SHAPE_CYLINDER) {
        return Shape_CylinderContainsPoint(p, origin, &body->cylinder);
    }
    return Shape_HullContainsPoint(p, origin, &body->hull);
}
