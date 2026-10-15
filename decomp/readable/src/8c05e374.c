#include "game.h"

/* The six face normals of a box, in the order Lib_BoxBoxContact takes them: +axis 2, -axis 0, -axis 1,
 * +axis 0, +axis 1, -axis 2. */
static void ContactBoxBox_FaceNormals(Vec3 normals[6], const BoxBody *box)
{
    normals[0] = box->axes.row[2];
    CollVec_Negate(&normals[1], &box->axes.row[0]);
    CollVec_Negate(&normals[2], &box->axes.row[1]);
    normals[3] = box->axes.row[0];
    normals[4] = box->axes.row[1];
    CollVec_Negate(&normals[5], &box->axes.row[2]);
}

/* Box against box. Returns 1 and writes out when the boxes overlap with a depth below -0.0001, else 0. */
u32 Shape_ContactBoxBox(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BoxBody *boxA = &SHAPE_BODY(a->shape)->box;
    const BoxBody *boxB = &SHAPE_BODY(b->shape)->box;
    Vec3 centerA;
    Vec3 centerB;
    Vec3 cornersA[BOUND_CORNER_COUNT];
    Vec3 cornersB[BOUND_CORNER_COUNT];
    Vec3 normalsA[6];
    Vec3 normalsB[6];

    /* Bounding spheres first. */
    CollVec_Add(&centerA, &boxA->bound.center, &a->offset);
    CollVec_Add(&centerB, &boxB->bound.center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB, boxA->bound.radius, boxB->bound.radius) == 0u) {
        return 0u;
    }

    /* Separating axis test with the box centres. */
    CollVec_Add(&centerA, &boxA->center, &a->offset);
    CollVec_Add(&centerB, &boxB->center, &b->offset);
    if (Lib_ObbSeparatingAxis((const f32 *)&boxA->axes, (const f32 *)&boxA->half_size, (const f32 *)&centerA,
                              (const f32 *)&boxB->axes, (const f32 *)&boxB->half_size, (const f32 *)&centerB) != 0u) {
        return 0u;
    }

    Box_GetCorners(cornersA, &boxA->axes, &boxA->half_size, &centerA);
    Box_GetCorners(cornersB, &boxB->axes, &boxB->half_size, &centerB);

    ContactBoxBox_FaceNormals(normalsA, boxA);
    ContactBoxBox_FaceNormals(normalsB, boxB);

    Lib_BoxBoxContact(out, (const f32 *)cornersA, (const f32 *)cornersB, (const f32 *)normalsA,
                      (const f32 *)normalsB);

    return (out->depth > -0.0001f) ? 0u : 1u;
}
