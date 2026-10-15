#include "game.h"

/* Single-precision square root, the fsqrt FRn instruction. */
f32 sqrtf(f32 x);

/* Length of *v. Vec3_LengthSq computes the value that is square-rooted here. */
f32 Vec3_Length(const Vec3 *v)
{
    f32 squared_length;

    squared_length = Vec3_LengthSq(v);
    return sqrtf(squared_length);
}
