#include "game.h"

/* Sets XMTRX = xf * XMTRX: the transform loader runs through Xmtrx_PreMulLoaded. */
void Xmtrx_PreMulTransform(const Transform *xf)
{
    Xmtrx_PreMulLoaded(xf, (XmtrxLoadFn)Xmtrx_LoadTransform);
}
