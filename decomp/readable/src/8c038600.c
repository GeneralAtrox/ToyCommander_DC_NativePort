#include "game.h"

/* Component-wise difference out = a - b. All inputs are read before out is written, so out may alias a or b. */
Vec3 *CornerVec3_Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    out->z = z;
    out->y = y;
    out->x = x;
    return out;
}
