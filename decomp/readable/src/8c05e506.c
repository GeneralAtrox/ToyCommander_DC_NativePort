#include "game.h"

/* Contact test of a box (a) against a cylinder (b). The bounding spheres are tested first; if they overlap, the
 * box's corners and face normals and the cylinder's end points are placed in world space and passed to
 * Lib_CapsuleBoxContact. Returns 0 when the spheres do not overlap. */
u32 Shape_ContactBoxCylinder(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BoxBody *box = &SHAPE_BODY(a->shape)->box;
    const CylinderBody *cylinder = &SHAPE_BODY(b->shape)->cylinder;
    /* Each of these two vectors is reused in turn (the bounding centres, then the box centre and the cylinder
     * ends); the callees get the same storage every time. */
    Vec3 pointA;
    Vec3 pointB;
    Vec3 corners[HULL_CORNERS];
    Vec3 normals[HULL_FACES];
    u32 overlap;

    CollVec_Add(&pointA, &box->bound.center, &a->offset);
    CollVec_Add(&pointB, &cylinder->bound.center, &b->offset);
    overlap = Lib_SphereOverlap((const f32 *)&pointA, (const f32 *)&pointB,
                                box->bound.radius, cylinder->bound.radius);
    if (overlap == 0u) {
        return 0u;
    }

    CollVec_Add(&pointA, &box->center, &a->offset);
    Box_GetCorners(corners, &box->axes, &box->half_size, &pointA);

    CollVec_Add(&pointA, &cylinder->end_a, &b->offset);
    CollVec_Add(&pointB, &cylinder->end_b, &b->offset);

    /* Face normals in the order of the box hull: +axes[2], -axes[0], -axes[1], +axes[0], +axes[1], -axes[2]. */
    normals[0] = box->axes.row[2];
    CollVec_Negate(&normals[1], &box->axes.row[0]);
    CollVec_Negate(&normals[2], &box->axes.row[1]);
    normals[3] = box->axes.row[0];
    normals[4] = box->axes.row[1];
    CollVec_Negate(&normals[5], &box->axes.row[2]);

    return Lib_CapsuleBoxContact(out, (const f32 *)corners, (const f32 *)normals, (const f32 *)&pointA,
                                 (const f32 *)&pointB, cylinder->radius_a, cylinder->radius_b);
}
