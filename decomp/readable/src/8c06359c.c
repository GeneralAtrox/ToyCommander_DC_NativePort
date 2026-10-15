#include "game.h"

/* Loads the middle column (y of each row) of m into the vector accumulator. */
void VecAcc_LoadColumn1(const Mat3 *m)
{
    sh4_set_fr(VACC_X, m->row[0].y);
    sh4_set_fr(VACC_Y, m->row[1].y);
    sh4_set_fr(VACC_Z, m->row[2].y);
}
