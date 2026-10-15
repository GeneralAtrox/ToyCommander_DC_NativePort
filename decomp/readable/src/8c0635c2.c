#include "game.h"

/* Negates the three vector accumulator registers fr12..fr14 in place. */
void VecAcc_Negate(void)
{
    sh4_set_fr(13, -sh4_fr(13));
    sh4_set_fr(14, -sh4_fr(14));
    sh4_set_fr(12, -sh4_fr(12));
}
