#include "game.h"

/* Floors the three working floats fr14, fr13 and fr12 in place. */
void VecAcc_Floor(void)
{
    f32 floored;

    floored = floorf(sh4_fr(14));
    sh4_set_fr(14, floored);

    floored = floorf(sh4_fr(13));
    sh4_set_fr(13, floored);

    floored = floorf(sh4_fr(12));
    sh4_set_fr(12, floored);
}
