#include "game.h"

/* Box against sphere: the sphere-box test with the shapes swapped, then the contact normal is flipped so it
 * points the other way. Returns 0 (and leaves out alone) when the shapes do not touch. */
u32 Shape_ContactBoxSphere(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    u32 touching;

    touching = Shape_ContactSphereBox(out, b, a);
    if (touching == 0u) {
        return 0u;
    }

    out->normal[0] = -out->normal[0];
    out->normal[1] = -out->normal[1];
    out->normal[2] = -out->normal[2];
    return 1u;
}
