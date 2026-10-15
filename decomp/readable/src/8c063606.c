#include "game.h"

/* Subtracts v from the vector accumulator (x in fr14, y in fr13, z in fr12). */
void VecAcc_Sub(const Vec3 *v)
{
    f32 accX = sh4_fr(VACC_X);
    f32 accY = sh4_fr(VACC_Y);
    f32 accZ = sh4_fr(VACC_Z);

    accX = accX - v->x;
    sh4_set_fr(VACC_X, accX);

    accY = accY - v->y;
    sh4_set_fr(VACC_Y, accY);

    accZ = accZ - v->z;
    sh4_set_fr(VACC_Z, accZ);
}
