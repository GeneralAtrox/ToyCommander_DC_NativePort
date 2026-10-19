#include "game.h"

/* Length of a vector: square root of its squared length. */
f32 Vec3_Magnitude(const Vec3 *v)
{
    f32 length_sq;

    length_sq = Vec3_LengthSq(v);
    return sh4_fsqrt_rm(length_sq);
}
