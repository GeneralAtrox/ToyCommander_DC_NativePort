#include "game.h"

/* Tests a cylinder shape (a) against a hull shape (b): the bounding spheres first, then the capsule against the
 * hull's box. Returns 1 when they touch. */
u32 Shape_OverlapCylinderHull(const ShapeRef *a, const ShapeRef *b)
{
    const ShapeBody *cylBody = SHAPE_BODY(a->shape);
    const ShapeBody *hullBody = SHAPE_BODY(b->shape);
    /* pointA and pointB hold the sphere centres first, then the capsule ends. */
    Vec3 pointA;
    Vec3 pointB;
    Vec3 corners[HULL_CORNERS];
    LibContact contact;

    CollVec_Add(&pointA, &cylBody->bound.center, &a->offset);
    CollVec_Add(&pointB, &hullBody->bound.center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&pointA, (const f32 *)&pointB,
                          cylBody->bound.radius, hullBody->bound.radius) == 0u) {
        return 0u;
    }

    CollVec_Add(&pointA, &cylBody->cylinder.end_a, &a->offset);
    CollVec_Add(&pointB, &cylBody->cylinder.end_b, &a->offset);
    Hull_OffsetCorners(corners, hullBody->hull.corners, &b->offset);

    if (Lib_CapsuleBoxContact(&contact, (const f32 *)corners, (const f32 *)hullBody->hull.normals,
                              (const f32 *)&pointA, (const f32 *)&pointB,
                              cylBody->cylinder.radius_a, cylBody->cylinder.radius_b) != 0u) {
        return 1u;
    }
    return 0u;
}
