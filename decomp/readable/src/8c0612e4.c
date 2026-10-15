#include "game.h"

/* Squared length of v. Each square and each partial sum is stored in an f32 local so the
 * rounding matches the SH-4 fipr result. */
f32 Vec3_LengthSq(const Vec3 *v)
{
    f32 xx = v->x * v->x;
    f32 yy = v->y * v->y;
    f32 zz = v->z * v->z;
    f32 xxyy = xx + yy;
    f32 lengthSq = xxyy + zz;

    return lengthSq;
}
