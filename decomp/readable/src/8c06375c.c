#include "game.h"

f32 Quat_LengthSq(const Quat *q)
{
    f32 x1, x2;

    x1 = Vec3_LengthSq((const Vec3 *)q);
    x2 = q->w;
    return sh4_fmac(x2, x2, x1);
}
