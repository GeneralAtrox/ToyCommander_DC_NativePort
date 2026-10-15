#include "game.h"

/* Inverts the matrix, then multiplies and pops the matrix stack. */
void Xmtrx_InvertMulPop2(void)
{
    Xmtrx_InvertRigid();
    Xmtrx_MulPop();
}
