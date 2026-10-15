#include "game.h"

/* Pushes the current matrix, loads the inverse of xf as the current matrix, then multiplies the pushed matrix
 * into it and pops the result. */
void Xmtrx_PreMulInverseTransform2(const Transform *xf)
{
    Xmtrx_Push();
    Xmtrx_LoadInverseTransform(xf);
    Xmtrx_MulPop();
}
