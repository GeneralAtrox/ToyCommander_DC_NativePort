#include "game.h"

/* Contact test of a sphere (a) against a box (b). The two bounding spheres must overlap first. On contact the
 * box's corners and face normals are built, the contact is written to out, and its depth is negated. */
u32 Shape_ContactSphereBox(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *sphere = a->shape;
    const BodyShape *box = b->shape;
    Vec3 sphere_center;
    Vec3 box_center;
    Vec3 corners[8];
    Vec3 normals[6];

    CollVec_Add(&sphere_center, &sphere->center, &a->offset);
    CollVec_Add(&box_center, &box->center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&sphere_center, (const f32 *)&box_center, sphere->radius, box->radius) == 0) {
        return 0;
    }

    CollVec_Add(&box_center, &box->box_center, &b->offset);
    Box_GetCorners(corners, &box->axes, &box->size, &box_center);

    normals[0] = box->axes.row[2];
    CollVec_Negate(&normals[1], &box->axes.row[0]);
    CollVec_Negate(&normals[2], &box->axes.row[1]);
    normals[3] = box->axes.row[0];
    normals[4] = box->axes.row[1];
    CollVec_Negate(&normals[5], &box->axes.row[2]);

    Lib_SphereBoxContact(out, (const f32 *)&sphere_center, (const f32 *)corners, (const f32 *)normals,
                         sphere->radius);

    if (0.0001f > out->depth) {
        return 0;
    }
    out->depth = -out->depth;
    return 1;
}
