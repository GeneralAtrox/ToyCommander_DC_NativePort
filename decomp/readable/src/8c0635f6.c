#include "game.h"

/* Adds scale * *v into the vector accumulator (fr14 = x, fr13 = y, fr12 = z). Returns scale. */
f32 VecAcc_AddScaled(const Vec3 *v, f32 scale)
{
    f32 accX = sh4_fr(VACC_X);
    f32 accY = sh4_fr(VACC_Y);
    f32 accZ = sh4_fr(VACC_Z);

    accX = scale * v->x + accX;
    sh4_set_fr(VACC_X, accX);

    accY = scale * v->y + accY;
    sh4_set_fr(VACC_Y, accY);

    accZ = scale * v->z + accZ;
    sh4_set_fr(VACC_Z, accZ);

    return scale;
}
