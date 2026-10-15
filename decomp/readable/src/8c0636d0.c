#include "game.h"

/* Returns the reciprocal square root of the squared length of the current vector. */
f32 VecAcc_InvLength(void)
{
    f32 lengthSq = VecAcc_LengthSq();
    return sh4_fsrra(lengthSq);
}
