#include "game.h"

/* Length of the accumulated vector: the square root of VecAcc_LengthSq(). */
f32 VecAcc_Length(void)
{
    f32 lengthSq;

    lengthSq = VecAcc_LengthSq();
    return sh4_fsqrt_rm(lengthSq);
}
