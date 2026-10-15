#include "game.h"

/* Overlap test of a box (a) and a hull (b). The bounding spheres are tested first; then the box's corners and
 * face normals are tested against the hull with Lib_BoxOverlapBox. */
u32 Shape_OverlapBoxHull(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shapeA = a->shape;
    const BodyShape *shapeB = b->shape;
    const BoxBody *box = &SHAPE_BODY(shapeA)->box;
    const HullBody *hull = &SHAPE_BODY(shapeB)->hull;
    Vec3 centerA;
    Vec3 centerB;
    Vec3 boxCorners[HULL_CORNERS];
    /* The hull corners reuse the buffer that holds the box centre: Box_GetCorners is the only reader of the centre,
     * and it runs before Hull_OffsetCorners writes the corners. */
    Vec3 hullCorners[HULL_CORNERS];
    Vec3 boxNormals[HULL_FACES];

    CollVec_Add(&centerA, &shapeA->center, &a->offset);
    CollVec_Add(&centerB, &shapeB->center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB, shapeA->radius, shapeB->radius) == 0u) {
        return 0;
    }

    CollVec_Add(&hullCorners[0], &box->center, &a->offset);
    Box_GetCorners(boxCorners, &box->axes, &box->half_size, &hullCorners[0]);
    Hull_OffsetCorners(hullCorners, hull->corners, &b->offset);

    /* Box faces: +axes[2], -axes[0], -axes[1], +axes[0], +axes[1], -axes[2]. */
    boxNormals[0] = box->axes.row[2];
    CollVec_Negate(&boxNormals[1], &box->axes.row[0]);
    CollVec_Negate(&boxNormals[2], &box->axes.row[1]);
    boxNormals[3] = box->axes.row[0];
    boxNormals[4] = box->axes.row[1];
    CollVec_Negate(&boxNormals[5], &box->axes.row[2]);

    return Lib_BoxOverlapBox((const f32 *)boxCorners, (const f32 *)hullCorners, (const f32 *)boxNormals,
                             (const f32 *)hull->normals) != 0u;
}
