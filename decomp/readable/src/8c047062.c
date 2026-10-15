#include "game.h"

/* Tests whether point p lies inside any shape of the body. The first shape record is a bounding shape when the
 * model has more shapes (shape_count > 0), so the tests start after it; shape_count 0 tests that one record. */
s32 Body_ContainsPoint(RigidBody *body, const Vec3 *p)
{
    const BodyShape *shape;
    const Vec3 *origin;
    BodyModel *model;
    s32 count;
    s32 i;

    shape = body->shapes;
    if (shape == NULL) {
        return 0;
    }

    model = body->model;
    if (model == NULL) {
        return 0;
    }

    origin = &body->xform.pos;
    count = model->shape_count;
    if (count > 0) {
        shape = Shape_Next(shape);
    } else {
        count = count + 1;
    }

    if (count <= 0) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        if (Shape_ContainsPoint(p, origin, shape) != 0) {
            return 1;
        }
        shape = Shape_Next(shape);
    }

    return 0;
}
