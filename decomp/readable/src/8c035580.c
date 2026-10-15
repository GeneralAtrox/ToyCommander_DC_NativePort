#include "game.h"

/* out = a + b, component by component. Returns out. */
Vec3 *ShapeVec_Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    /* Read all inputs before writing: out may overlap a or b. */
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
