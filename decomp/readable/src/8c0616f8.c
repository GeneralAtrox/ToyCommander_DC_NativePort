#include "game.h"

/* Swaps the matrix stack top, inverts it as a rigid transform, then multiplies the popped matrix in. */
void Xmtrx_PreMulPoppedInverse(void)
{
    Xmtrx_SwapTop();
    Xmtrx_InvertRigid();
    Xmtrx_MulPop();
}
