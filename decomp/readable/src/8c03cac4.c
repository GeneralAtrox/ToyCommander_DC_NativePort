#include "game.h"

/* Cross product out = a x b. Both inputs are read before anything is written, so out may alias a or b. */
Vec3 *K11Math_Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;

    f32 x = ay * bz - az * by;
    f32 y = az * bx - ax * bz;
    f32 z = ax * by - ay * bx;

    out->z = z;
    out->y = y;
    out->x = x;
    return out;
}
