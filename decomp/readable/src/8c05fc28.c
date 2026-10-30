#include "game.h"

/* The pair tests are also handed the body (a third argument the table type omits). */
typedef u32 (*ShapeOverlapBodyFn)(const ShapeRef *a, const ShapeRef *b, const RigidBody *body);

/* Nonzero when the shape overlaps any shape of the body. A body with shapes after its bounding record skips that
 * record; each remaining record is tested in turn, with the pair table picked by both shape types. */
u32 Shape_OverlapsBody(const BodyShape *shape, const Vec3 *offset, const RigidBody *body)
{
    ShapeRef a;
    ShapeRef b;
    ShapeOverlapBodyFn overlap;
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

    for (; count > 0; count--) {
        overlap = (ShapeOverlapBodyFn)g_shapeOverlapFns[((u32)a.shape->type << 2) | (u32)b.shape->type];
        if (overlap(&a, &b, body) != 0) {
            return 1;
        }
        b.shape = Shape_Next(b.shape);
    }
    return 0;
}
