#include "game.h"

/* out = a + b * scale, component by component. Every input is read before
   out is written, so out may be the same vector as a or b. */
Vec3 *CamVec_MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, f32 scale)
{
    f32 x = scale * b->x + a->x;
    f32 y = scale * b->y + a->y;
    f32 z = scale * b->z + a->z;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
