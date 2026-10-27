#include "game.h"

/* Dot product of two Vec3, one fipr over the four lanes. The w lane is zero: it only matters for the sign of a zero
 * sum (it turns -0 into +0). */
f32 Vec3_Dot(const Vec3 *a, const Vec3 *b)
{
    f32 a_vec[4];
    f32 b_vec[4];

    b_vec[0] = b->x;
    b_vec[1] = b->y;
    b_vec[2] = b->z;
    b_vec[3] = 0.0f;

    a_vec[0] = a->x;
    a_vec[1] = a->y;
    a_vec[2] = a->z;
    a_vec[3] = 0.0f;

    return sh4_fipr(b_vec, a_vec);
}
