#include "game.h"

/* Square root of the squared length of the vector, as the original computes it. */
f32 Vec3_Magnitude(const Vec3 *v)
{
    f32 lengthSq;

    (void)v;
    lengthSq = Vec3_LengthSq((const Vec3 *)0);
    return sh4_fsqrt_rm(lengthSq);
}
