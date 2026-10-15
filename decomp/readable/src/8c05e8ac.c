#include "game.h"

/* Contact test between two sphere-bounded shapes placed in the world. Returns 0 when the spheres do not
 * overlap or the contact is shallower than 0.0001; otherwise fills out and stores the depth negated. */
u32 Shape_ContactSphereSphere(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    Vec3 centerA;
    Vec3 centerB;

    CollVec_Add(&centerA, &a->shape->center, &a->offset);
    CollVec_Add(&centerB, &b->shape->center, &b->offset);
    if (Lib_SphereOverlap(&centerA.x, &centerB.x, a->shape->radius, b->shape->radius) == 0) {
        return 0;
    }
    Lib_SphereSphereContact(out, &centerA.x, &centerB.x, a->shape->radius, b->shape->radius);
    if (out->depth < 0.0001f) {
        return 0;
    }
    out->depth = -out->depth;
    return 1;
}
