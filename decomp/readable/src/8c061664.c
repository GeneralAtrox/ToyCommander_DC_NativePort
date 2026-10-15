#include "game.h"

/* XMTRX = XMTRX * m: the matrix is applied to a point first, then the current XMTRX. */
void Xmtrx_MulMat3(const Mat3 *m)
{
    Xmtrx_MulLoaded(m, (XmtrxLoadFn)Xmtrx_LoadMat3);
}
