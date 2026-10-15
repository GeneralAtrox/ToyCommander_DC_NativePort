#include "game.h"

/* Loads the third column of m (the z component of each row) into the vector accumulator. */
void VecAcc_LoadColumn2(const Mat3 *m)
{
    sh4_set_fr(VACC_X, m->row[0].z);
    sh4_set_fr(VACC_Y, m->row[1].z);
    sh4_set_fr(VACC_Z, m->row[2].z);
}
