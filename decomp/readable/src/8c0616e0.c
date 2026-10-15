#include "game.h"

/* Sets XMTRX = inverse(xf) * XMTRX: runs Xmtrx_LoadInverseTransform through Xmtrx_PreMulLoaded. */
void Xmtrx_PreMulInverseTransform(const Transform *xf)
{
    Xmtrx_PreMulLoaded(xf, (XmtrxLoadFn)Xmtrx_LoadInverseTransform);
}
