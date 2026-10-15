#include "game.h"

/* Rounds the three accumulator components fr12..fr14 up to whole numbers. */
void VecAcc_Ceil(void)
{
    sh4_set_fr(14, ceilf(sh4_fr(14)));
    sh4_set_fr(13, ceilf(sh4_fr(13)));
    sh4_set_fr(12, ceilf(sh4_fr(12)));
}
