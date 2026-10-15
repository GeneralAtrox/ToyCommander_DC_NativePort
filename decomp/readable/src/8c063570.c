#include "game.h"

/* Clears the three accumulator registers fr12..fr14 to +0.0f. */
void VecAcc_Zero(void)
{
    f32 zero;

    zero = 0.0f;
    sh4_set_fr(12, zero);
    sh4_set_fr(13, zero);
    sh4_set_fr(14, zero);
}
