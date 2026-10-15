#include "game.h"

/* Box (a) against capsule (b, a BODY_SHAPE_CYLINDER): the bounding spheres first, then the capsule's end points
 * and radii against the box's corners and face normals. */
u32 Shape_OverlapBoxCylinder(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *box = a->shape;
    const BodyShape *cyl = b->shape;
    const CylinderBody *capsule = &SHAPE_BODY(cyl)->cylinder;
    /* World-space points, reused: first the two sphere centres, then the box centre and the capsule ends. */
    Vec3 posA;
    Vec3 posB;
    Vec3 corners[BOUND_CORNER_COUNT];
    Vec3 faceNormals[HULL_FACES];
    LibContact contact;

    CollVec_Add(&posA, &box->center, &a->offset);
    CollVec_Add(&posB, &cyl->center, &b->offset);
    if (Lib_SphereOverlap(&posA.x, &posB.x, box->radius, cyl->radius) == 0u) {
        return 0u;
    }

    CollVec_Add(&posA, &box->box_center, &a->offset);
    Box_GetCorners(corners, &box->axes, &box->size, &posA);

    CollVec_Add(&posA, &capsule->end_a, &b->offset);
    CollVec_Add(&posB, &capsule->end_b, &b->offset);

    /* Face normals in the order the contact test expects: +z, -x, -y, +x, +y, -z of the box axes. */
    faceNormals[0] = box->axes.row[2];
    CollVec_Negate(&faceNormals[1], &box->axes.row[0]);
    CollVec_Negate(&faceNormals[2], &box->axes.row[1]);
    faceNormals[3] = box->axes.row[0];
    faceNormals[4] = box->axes.row[1];
    CollVec_Negate(&faceNormals[5], &box->axes.row[2]);

    return Lib_CapsuleBoxContact(&contact, &corners[0].x, &faceNormals[0].x, &posA.x, &posB.x,
                                 capsule->radius_a, capsule->radius_b);
}
