#include "game.h"

Vec3 *CamVec_Lerp(Vec3 *out, const Vec3 *from, const Vec3 *to, f32 t)
{
    f32 x1, x2, x3, x4, x5;

    x1 = from->x;
    x2 = from->y;
    x3 = from->z;
    x4 = sh4_fmac(t, to->x - x1, x1);
    x5 = sh4_fmac(t, to->y - x2, x2);
    out->z = sh4_fmac(t, to->z - x3, x3);
    out->y = x5;
    out->x = x4;
    return out;
}
