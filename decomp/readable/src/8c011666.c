#include "game.h"

Vec3 *CamVec_AddScaled(Vec3 *v, const Vec3 *add, f32 scale)
{
    f32 x1, x2;

    x1 = sh4_fmac(scale, add->y, v->y);
    x2 = sh4_fmac(scale, add->x, v->x);
    v->z = sh4_fmac(scale, add->z, v->z);
    v->y = x1;
    v->x = x2;
    return v;
}
