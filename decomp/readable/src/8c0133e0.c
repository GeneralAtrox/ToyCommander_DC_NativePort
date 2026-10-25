#include "game.h"

Vec3 *K10Math_AddScaled(Vec3 *a, const Vec3 *b, f32 s)
{
    f32 x1, x2;

    x1 = sh4_fmac(s, b->y, a->y);
    x2 = sh4_fmac(s, b->x, a->x);
    a->z = sh4_fmac(s, b->z, a->z);
    a->y = x1;
    a->x = x2;
    return a;
}
