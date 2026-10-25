#include "game.h"

Quat *Quat_Normalize(Quat *out, const Quat *q)
{
    f32 x1, x2, x3, x4, x5;

    x1 = Vec3_LengthSq((const Vec3 *)q);
    x2 = q->w;
    x3 = q->y;
    x4 = sh4_fsrra(sh4_fmac(x2, x2, x1));
    x5 = q->x * x4;
    out->z = q->z * x4;
    out->y = x3 * x4;
    out->x = x5;
    out->w = x4 * q->w;
    return out;
}
