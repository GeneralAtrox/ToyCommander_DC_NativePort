#include "game.h"

/* Contact between a hull and a sphere: runs the sphere-hull test with the shapes swapped, then flips the
 * contact normal so it points from the hull to the sphere. */
u32 Shape_ContactHullSphere(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    u32 hit;

    hit = Shape_ContactSphereHull(out, b, a);
    if (hit == 0u) {
        return 0u;
    }

    out->normal[0] = -out->normal[0];
    out->normal[1] = -out->normal[1];
    out->normal[2] = -out->normal[2];
    return 1u;
}
