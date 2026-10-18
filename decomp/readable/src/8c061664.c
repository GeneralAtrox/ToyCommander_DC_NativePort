#include "game.h"

/* Multiplies the XMTRX bank by the matrix m (XMTRX = XMTRX * m). */
void Xmtrx_MulMat3(const Mat3 *m)
{
    Xmtrx_MulLoaded(m, Xmtrx_LoadMat3, sh4_fr(12));
}
