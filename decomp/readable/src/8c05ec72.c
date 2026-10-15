#include "game.h"

/* Contact between two hull shapes. Both bounding spheres must overlap, then both boxes; the contact is
 * reported only when its depth is at most -1e-4. */
u32 Shape_ContactHullHull(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shapeA = a->shape;
    const BodyShape *shapeB = b->shape;
    const HullBody *hullA = &SHAPE_BODY(shapeA)->hull;
    const HullBody *hullB = &SHAPE_BODY(shapeB)->hull;
    Vec3 centerA;
    Vec3 centerB;
    Vec3 worldCornersA[HULL_CORNERS];
    Vec3 worldCornersB[HULL_CORNERS];

    CollVec_Add(&centerA, &shapeA->center, &a->offset);
    CollVec_Add(&centerB, &shapeB->center, &b->offset);
    if (!Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB, shapeA->radius, shapeB->radius)) {
        return 0u;
    }

    Hull_OffsetCorners(worldCornersA, hullA->corners, &a->offset);
    Hull_OffsetCorners(worldCornersB, hullB->corners, &b->offset);
    if (!Lib_BoxOverlapBox((const f32 *)worldCornersA, (const f32 *)worldCornersB,
                           (const f32 *)hullA->normals, (const f32 *)hullB->normals)) {
        return 0u;
    }

    Lib_BoxBoxContact(out, (const f32 *)worldCornersA, (const f32 *)worldCornersB,
                      (const f32 *)hullA->normals, (const f32 *)hullB->normals);
    if (out->depth > -1e-4f) {
        return 0u;
    }
    return 1u;
}
