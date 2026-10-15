#include "game.h"

/* Cylinder-vs-sphere overlap test. The sphere-vs-cylinder routine takes its operands in the opposite order. */
u32 Shape_OverlapCylinderSphere(const ShapeRef *a, const ShapeRef *b)
{
    return Shape_OverlapSphereCylinder(b, a);
}
