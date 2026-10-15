#include "game.h"

/* Dot product of the vector (x, y, z) with the (fr12, fr13, fr14) accumulator
   registers, using the FPU's fipr instruction. */
f32 VecAcc_DotXyz(f32 x, f32 y, f32 z)
{
    f32 accum[4];
    f32 vec[4];

    sh4_set_fr(15, 0.0f);

    accum[0] = sh4_fr(12);
    accum[1] = sh4_fr(13);
    accum[2] = sh4_fr(14);
    accum[3] = 0.0f;

    vec[0] = z;
    vec[1] = y;
    vec[2] = x;
    vec[3] = 0.0f;

    return sh4_fipr(accum, vec);
}
