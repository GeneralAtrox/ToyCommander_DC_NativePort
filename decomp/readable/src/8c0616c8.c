#include "game.h"

/* Pre-multiplies XMTRX by the inverse of rot's rotation (XMTRX = rot^-1 * XMTRX). */
void Xmtrx_PreMulRotInverse(const Mat3 *rot)
{
    Xmtrx_PreMulLoaded(rot, Xmtrx_LoadRotInverse, sh4_fr(12));
}
