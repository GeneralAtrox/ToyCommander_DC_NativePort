#include "game.h"

/* XMTRX = m * XMTRX: runs the Mat3 loader through the shared premultiply path. */
void Xmtrx_PreMulMat3(const Mat3 *m)
{
    Xmtrx_PreMulLoaded(m, (XmtrxLoadFn)Xmtrx_LoadMat3);
}
