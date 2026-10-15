#include "game.h"

/* Xmtrx = Xmtrx_LoadRotInverse(rot) * Xmtrx: the rotation-inverse loader is applied to the left of the back bank. */
void Xmtrx_PreMulRotInverse(const Mat3 *rot)
{
    Xmtrx_PreMulLoaded(rot, (XmtrxLoadFn)Xmtrx_LoadRotInverse);
}
