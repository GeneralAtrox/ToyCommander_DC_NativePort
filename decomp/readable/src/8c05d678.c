#include "game.h"

/* Hull against box contact: runs the box-hull test with the two shapes swapped, then negates the
 * normal so it refers to the original order. Returns 0 when there is no contact. */
u32 Shape_ContactHullBox(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    f32 *normal;

    if (Shape_ContactBoxHull(out, b, a) == 0) {
        return 0;
    }

    normal = out->normal;
    normal[0] = -normal[0];
    normal[1] = -normal[1];
    normal[2] = -normal[2];
    return 1;
}
