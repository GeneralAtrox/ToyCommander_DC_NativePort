#include "game.h"

/* Single-precision square root, the C counterpart of the SH-4 fsqrt instruction. */
f32 sqrtf(f32 x);

/* Length of a vector: the square root of its squared length. */
f32 SplineVec_Length(const Vec3 *v)
{
    return sqrtf(Vec3_LengthSq(v));
}
