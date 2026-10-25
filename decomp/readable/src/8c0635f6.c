#include "game.h"

f32 VecAcc_AddScaled(const Vec3 *v, f32 scale)
{
    f32 x1, x2;

    x1 = sh4_fmac(scale, v->x, sh4_fr(VACC_X));
    x2 = sh4_fmac(scale, v->y, sh4_fr(VACC_Y));
    sh4_set_fr(VACC_Z, sh4_fmac(scale, v->z, sh4_fr(VACC_Z)));
    sh4_set_fr(VACC_Y, x2);
    sh4_set_fr(VACC_X, x1);
    return scale;
}
