#include "game.h"

/* Replaces each of fr12..fr14 with its reciprocal (1.0 / value). */
void VecAcc_Reciprocal(void)
{
    f32 one = 1.0f;
    f32 x = sh4_fr(14);
    f32 y = sh4_fr(13);
    f32 z = sh4_fr(12);

    sh4_set_fr(14, one / x);
    sh4_set_fr(13, one / y);
    sh4_set_fr(12, one / z);
}
