#include "game.h"

/* Reciprocal square root of the squared length of v. */
f32 Vec3_InvMagnitude(const Vec3 *v)
{
    f32 lengthSq;

    lengthSq = Vec3_LengthSq(v);
    return sh4_fsrra(lengthSq);
}
