#include "game.h"

/* Squared length of the 3-vector held in fr12..fr14 (fr15 is zero, so the 4-element dot product is the 3-element one). */
f32 VecAcc_LengthSq(void)
{
    f32 vec[4];
    f32 lengthSq;

    vec[0] = sh4_fr(12);
    vec[1] = sh4_fr(13);
    vec[2] = sh4_fr(14);
    vec[3] = 0.0f;

    lengthSq = sh4_fipr(vec, vec);
    sh4_set_fr(15, lengthSq);

    return lengthSq;
}
