#include "game.h"

/* Loads the first x component of each row of m into the vector accumulator: row 0 -> x, row 1 -> y, row 2 -> z. */
void VecAcc_LoadColumn0(const Mat3 *m)
{
    sh4_set_fr(VACC_X, m->row[0].x);
    sh4_set_fr(VACC_Y, m->row[1].x);
    sh4_set_fr(VACC_Z, m->row[2].x);
}
