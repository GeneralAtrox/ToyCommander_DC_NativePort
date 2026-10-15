#include "game.h"

/* Cylinder against sphere: runs the sphere-cylinder test with the shapes swapped, then flips the normal back. */
u32 Shape_ContactCylinderSphere(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    if (Shape_ContactSphereCylinder(out, b, a) == 0) {
        return 0;
    }

    out->normal[0] = -out->normal[0];
    out->normal[1] = -out->normal[1];
    out->normal[2] = -out->normal[2];
    return 1;
}
