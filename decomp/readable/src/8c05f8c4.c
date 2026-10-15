#include "game.h"

/* Tests whether shape a overlaps shape b. Delegates to the box-hull test with the arguments in reversed order. */
u32 Shape_OverlapHullBox(const ShapeRef *a, const ShapeRef *b)
{
    return Shape_OverlapBoxHull(b, a);
}
