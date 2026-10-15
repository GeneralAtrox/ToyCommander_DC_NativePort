#include "game.h"

/* Tests two box shapes placed in the world for overlap: their bounding spheres must overlap, then no
 * separating axis of the two boxes may exist. Returns 1 when they overlap, 0 otherwise. */
u32 Shape_OverlapBoxBox(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shapeA = a->shape;
    const BodyShape *shapeB = b->shape;
    Vec3 centerA;
    Vec3 centerB;
    u32 separated;

    CollVec_Add(&centerA, &shapeA->center, &a->offset);
    CollVec_Add(&centerB, &shapeB->center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB, shapeA->radius, shapeB->radius) == 0) {
        return 0;
    }

    CollVec_Add(&centerA, &shapeA->box_center, &a->offset);
    CollVec_Add(&centerB, &shapeB->box_center, &b->offset);
    separated = Lib_ObbSeparatingAxis((const f32 *)&shapeA->axes, (const f32 *)&shapeA->size,
                                      (const f32 *)&centerA, (const f32 *)&shapeB->axes,
                                      (const f32 *)&shapeB->size, (const f32 *)&centerB);
    if (separated == 0) {
        return 1;
    }
    return 0;
}
