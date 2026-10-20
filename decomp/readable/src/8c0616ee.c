#include "game.h"

/* Inverts the rigid transform, then multiplies it into the matrix stack top. */
void fn_8c0616ee(u32 param_r4)
{
    /* param_r4 is not used by either callee. */
    (void)param_r4;

    Xmtrx_InvertRigid();
    Xmtrx_MulPop();
}
