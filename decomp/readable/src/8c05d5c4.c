#include "game.h"

/* Returns 1 / |v| for a vector, using the hardware reciprocal square root estimate. */
f32 CollVec_InvLength(const Vec3 *v)
{
    f32 lengthSq = Vec3_LengthSq(v);

    return sh4_fsrra(lengthSq);
}
