#include "game.h"

/* Tests whether two placed shapes overlap as bounding spheres. Each sphere centre is the
 * shape's bounding centre moved by the shape's offset. */
u32 Shape_OverlapSphereSphere(const ShapeRef *a, const ShapeRef *b)
{
    Vec3 centerA;
    Vec3 centerB;
    f32 radiusA;
    f32 radiusB;

    CollVec_Add(&centerA, &a->shape->center, &a->offset);
    CollVec_Add(&centerB, &b->shape->center, &b->offset);
    radiusA = a->shape->radius;
    radiusB = b->shape->radius;

    if (Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB, radiusA, radiusB) != 0u) {
        return 1u;
    }
    return 0u;
}
