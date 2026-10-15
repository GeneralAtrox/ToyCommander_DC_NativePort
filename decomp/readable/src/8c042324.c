#include "game.h"

/* out = a - b, component by component. Both inputs are read before anything is written, so out may alias a or b. */
Vec3 *SplineVec_Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 x;
    f32 y;
    f32 z;

    x = a->x - b->x;
    y = a->y - b->y;
    z = a->z - b->z;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
