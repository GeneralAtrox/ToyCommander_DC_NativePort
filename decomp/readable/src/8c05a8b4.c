#include "game.h"

/* out = a x b. All components are computed before any write, so out may alias a or b. */
Vec3 *ContactVec_Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
