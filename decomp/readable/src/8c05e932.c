#include "game.h"

/* Contact test of a sphere shape (a) against a tapered cylinder shape (b), each moved by its ShapeRef offset.
 * Returns 0 when the bounding spheres do not overlap. Otherwise the contact is written to out, and the
 * result is 1 when its depth is below -0.0001 (the sphere is in the cylinder). */
u32 Shape_ContactSphereCylinder(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *sphere = a->shape;
    const BodyShape *cylinder = b->shape;
    const CylinderBody *cyl = &SHAPE_BODY(cylinder)->cylinder;
    Vec3 sphereCenter;
    Vec3 cylPoint; /* the cylinder centre, then its end a (the same storage is reused) */
    Vec3 cylEndB;

    CollVec_Add(&sphereCenter, &sphere->center, &a->offset);
    CollVec_Add(&cylPoint, &cylinder->center, &b->offset);
    if (Lib_SphereOverlap(&sphereCenter.x, &cylPoint.x, sphere->radius, cylinder->radius) == 0) {
        return 0;
    }

    CollVec_Add(&cylPoint, &cyl->end_a, &b->offset);
    CollVec_Add(&cylEndB, &cyl->end_b, &b->offset);
    Lib_SphereTaperedCapsuleContact(out, &sphereCenter.x, &cylPoint.x, &cylEndB.x,
                                    sphere->radius, cyl->radius_a, cyl->radius_b);

    return (out->depth < -0.0001f) ? 1u : 0u;
}
