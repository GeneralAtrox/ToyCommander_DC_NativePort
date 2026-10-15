#include "game.h"

/* Scales the accumulator (fr14, fr13, fr12 = x, y, z) component-wise by v. */
void VecAcc_Mul(const Vec3 *v)
{
    sh4_set_fr(VACC_X, sh4_fr(VACC_X) * v->x);
    sh4_set_fr(VACC_Y, sh4_fr(VACC_Y) * v->y);
    sh4_set_fr(VACC_Z, sh4_fr(VACC_Z) * v->z);
}
