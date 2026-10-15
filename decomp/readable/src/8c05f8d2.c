#include "game.h"

/* Hull-vs-sphere overlap test with the operands swapped: the sphere-hull routine takes the sphere first. */
u32 Shape_OverlapHullSphere(const ShapeRef *a, const ShapeRef *b)
{
    return Shape_OverlapSphereHull(b, a);
}
