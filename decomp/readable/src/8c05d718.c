#include "game.h"

/* Hull against cylinder: runs the cylinder-hull test with the two shapes swapped, then flips the contact normal
 * so it points from the hull to the cylinder. */
u32 Shape_ContactHullCylinder(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    if (Shape_ContactCylinderHull(out, b, a) == 0) {
        return 0;
    }

    out->normal[0] = -out->normal[0];
    out->normal[1] = -out->normal[1];
    out->normal[2] = -out->normal[2];
    return 1;
}
