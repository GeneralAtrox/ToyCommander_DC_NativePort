#include "game.h"

/* Loads a Vec3 into the vector accumulator registers (x, y, z). */
void VecAcc_Load(const Vec3 *v)
{
    sh4_set_fr(VACC_X, v->x);
    sh4_set_fr(VACC_Y, v->y);
    sh4_set_fr(VACC_Z, v->z);
}
