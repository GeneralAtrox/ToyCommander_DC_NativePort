#include "game.h"

Vec3 *SplineVec_MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, f32 scale)
{
    f32 x1, x2;

    x1 = sh4_fmac(scale, b->y, a->y);
    x2 = sh4_fmac(scale, b->x, a->x);
    out->z = sh4_fmac(scale, b->z, a->z);
    out->y = x1;
    out->x = x2;
    return out;
}
