#include "game.h"

/* Cylinder-box contact: the box-cylinder test with its shapes swapped, then the normal is flipped back to point
 * from a to b. */
u32 Shape_ContactCylinderBox(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    s32 axis;

    if (Shape_ContactBoxCylinder(out, b, a) == 0) {
        return 0;
    }
    for (axis = 0; axis < 3; axis++) {
        out->normal[axis] = -out->normal[axis];
    }
    return 1;
}
