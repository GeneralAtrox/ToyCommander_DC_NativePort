#include "game.h"

/* Tests a box against a cylinder. The shape pair is passed to Shape_OverlapBoxCylinder in reverse order. */
u32 Shape_OverlapCylinderBox(const ShapeRef *a, const ShapeRef *b)
{
    return Shape_OverlapBoxCylinder(b, a);
}
