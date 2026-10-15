#include "game.h"

/* Tests a hull shape against a bounding sphere shape. Both shapes are placed by their ShapeRef offsets. Returns 1 when
 * the sphere of shape a touches the hull of shape b, 0 when it does not (or when the bounding spheres miss). */
u32 Shape_OverlapSphereHull(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shapeA = a->shape;
    const BodyShape *shapeB = b->shape;
    const ShapeBody *hullB = SHAPE_BODY(shapeB);
    Vec3 centerA;
    Vec3 centerB;
    Vec3 corners[HULL_CORNERS];
    LibContact contact;

    CollVec_Add(&centerA, &shapeA->center, &a->offset);
    CollVec_Add(&centerB, &shapeB->center, &b->offset);
    if (Lib_SphereOverlap(&centerA.x, &centerB.x, shapeA->radius, shapeB->radius) == 0u) {
        return 0u;
    }

    Hull_OffsetCorners(corners, hullB->hull.corners, &b->offset);
    Lib_SphereBoxContact(&contact, &centerA.x, &corners[0].x, &hullB->hull.normals[0].x, shapeA->radius);

    /* A negative depth means the sphere is outside the hull */
    if (0.0f > contact.depth) {
        return 0u;
    }
    return 1u;
}
