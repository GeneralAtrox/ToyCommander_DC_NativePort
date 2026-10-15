#include "game.h"

/* Squared length of a quaternion: the squared length of its vector part (x, y, z) plus w squared.
 * wSq is stored in an f32 local so the product is rounded before the add, as on SH-4. */
f32 Quat_LengthSq(const Quat *q)
{
    f32 vectorLengthSq;
    f32 wSq;

    vectorLengthSq = Vec3_LengthSq((const Vec3 *)q);
    wSq = q->w * q->w;
    return wSq + vectorLengthSq;
}
