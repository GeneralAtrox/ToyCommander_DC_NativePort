#include "game.h"

/* Writes the cross product a x b into out and returns out. All inputs are read before out is written,
 * so out may alias a or b. */
Vec3 *K10Math_Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;

    out->x = ay * bz - az * by;
    out->y = az * bx - ax * bz;
    out->z = ax * by - ay * bx;

    return out;
}
