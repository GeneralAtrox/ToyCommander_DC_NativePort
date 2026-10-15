#include "game.h"

/* Adds a Vec3 into the vector accumulator held in fr12..fr14. */
void VecAcc_Add(const Vec3 *v)
{
    sh4_set_fr(VACC_X, sh4_fr(VACC_X) + v->x);
    sh4_set_fr(VACC_Y, sh4_fr(VACC_Y) + v->y);
    sh4_set_fr(VACC_Z, sh4_fr(VACC_Z) + v->z);
}
