#include "game.h"

/* Divides the vector accumulator component-wise by v. */
void VecAcc_Div(const Vec3 *v)
{
    sh4_set_fr(VACC_X, sh4_fr(VACC_X) / v->x);
    sh4_set_fr(VACC_Y, sh4_fr(VACC_Y) / v->y);
    sh4_set_fr(VACC_Z, sh4_fr(VACC_Z) / v->z);
}
