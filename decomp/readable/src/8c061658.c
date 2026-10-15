#include "game.h"

/* Inverts the matrix with the rigid-body routine, then multiplies and pops the matrix stack. */
void Xmtrx_InvertMulPop(void)
{
    Xmtrx_InvertRigid();
    Xmtrx_MulPop();
}
