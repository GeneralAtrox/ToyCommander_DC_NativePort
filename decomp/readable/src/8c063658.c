#include "game.h"

/* Reverse-divides the accumulator by the vector: each component becomes v-component / accumulator-component. */
void VecAcc_RevDiv(const Vec3 *v)
{
    f32 divisor;

    divisor = sh4_fr(VACC_X);
    sh4_set_fr(VACC_X, v->x / divisor);

    divisor = sh4_fr(VACC_Y);
    sh4_set_fr(VACC_Y, v->y / divisor);

    divisor = sh4_fr(VACC_Z);
    sh4_set_fr(VACC_Z, v->z / divisor);
}
