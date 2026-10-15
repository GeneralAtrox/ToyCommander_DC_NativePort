#include "game.h"

/* out = a + b, component by component. out may alias a or b, so every sum is
 * computed from the inputs before any component of out is written. */
Vec3 *Vec3_Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 sum_x = a->x + b->x;
    f32 sum_y = a->y + b->y;
    f32 sum_z = a->z + b->z;

    out->x = sum_x;
    out->y = sum_y;
    out->z = sum_z;
    return out;
}
