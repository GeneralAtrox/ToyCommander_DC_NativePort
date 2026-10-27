#include "game.h"

/* Dot product of *v with (x, y, z). The SH-4 fipr works on 4-component vectors, so the
 * fourth component of both operands is 0; the sum is rounded once by sh4_fipr. */
f32 Vec3_DotXyz(const Vec3 *v, f32 x, f32 y, f32 z)
{
    f32 dir[4];
    f32 vec[4];

    dir[0] = x;
    dir[1] = y;
    dir[2] = z;
    dir[3] = 0.0f;
    vec[0] = v->x;
    vec[1] = v->y;
    vec[2] = v->z;
    vec[3] = 0.0f;
    return sh4_fipr(dir, vec);
}
