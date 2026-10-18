#include "game.h"

/* Premultiplies XMTRX by the Mat3 m: XMTRX = m * XMTRX. fr12 is passed through as the saved accumulator. */
void Xmtrx_PreMulMat3(const Mat3 *m)
{
    Xmtrx_PreMulLoaded(m, Xmtrx_LoadMat3, sh4_fr(12));
}
