#include "game.h"

/* Nonzero when the shape overlaps any shape of the body. A body with shapes after its bounding record skips that
 * record; each remaining record is tested in turn, with the pair table picked by both shape types. */
u32 Shape_OverlapsBody(const BodyShape *shape, const Vec3 *offset, const RigidBody *body)
{
    ShapeRef a;
    ShapeRef b;
    ShapeOverlapFn overlap;
    s32 count;

    a.shape = shape;
    a.offset = *offset;
    b.shape = body->shapes;
    b.offset = body->xform.pos;

    count = body->model->shape_count;
    if (count != 0) {
        b.shape = Shape_Next(b.shape);
    } else {
        count = 1;
    }

    while (count > 0) {
        overlap = g_shapeOverlapFns[((u32)a.shape->type << 2) | (u32)b.shape->type];
        if (overlap(&a, &b) != 0) {
            return 1;
        }
        b.shape = Shape_Next(b.shape);
        count = count - 1;
    }
    return 0;
}
