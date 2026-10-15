#include "game.h"

/* out = a + b * scale, component-wise. Every input is read before out is written, so out may alias a or b.
 * Each product is stored in an f32 local so it rounds to f32 before the add, as the SH-4 does. */
Vec3 *SplineVec_MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, f32 scale)
{
    f32 scaled_x;
    f32 scaled_y;
    f32 scaled_z;
    f32 x;
    f32 y;
    f32 z;

    scaled_x = scale * b->x;
    scaled_y = scale * b->y;
    scaled_z = scale * b->z;
    x = a->x + scaled_x;
    y = a->y + scaled_y;
    z = a->z + scaled_z;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
