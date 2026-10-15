#include "game.h"

/* Hull-vs-cylinder overlap test. The cylinder-hull test takes its operands in the opposite order, so swap them. */
u32 Shape_OverlapHullCylinder(const ShapeRef *a, const ShapeRef *b)
{
    return Shape_OverlapCylinderHull(b, a);
}
