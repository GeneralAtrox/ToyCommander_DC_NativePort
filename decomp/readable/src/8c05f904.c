#include "game.h"

/* Overlap test of two hull shapes placed in the world: the bounding spheres must meet first, then the box
 * corners of each hull are tested against the other's face normals. */
u32 Shape_OverlapHullHull(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shapeA = a->shape;
    const BodyShape *shapeB = b->shape;
    const HullBody *hullA = &SHAPE_BODY(shapeA)->hull;
    const HullBody *hullB = &SHAPE_BODY(shapeB)->hull;
    Vec3 centerA;
    Vec3 centerB;
    Vec3 cornersA[HULL_CORNERS];
    Vec3 cornersB[HULL_CORNERS];

    CollVec_Add(&centerA, &shapeA->center, &a->offset);
    CollVec_Add(&centerB, &shapeB->center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB, shapeA->radius, shapeB->radius) == 0) {
        return 0;
    }

    Hull_OffsetCorners(cornersA, hullA->corners, &a->offset);
    Hull_OffsetCorners(cornersB, hullB->corners, &b->offset);
    if (Lib_BoxOverlapBox((const f32 *)cornersA, (const f32 *)cornersB, (const f32 *)hullA->normals,
                          (const f32 *)hullB->normals) != 0) {
        return 1;
    }
    return 0;
}
