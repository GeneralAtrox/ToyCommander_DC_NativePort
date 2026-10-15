#include "game.h"

/* XMTRX = XMTRX * xf: the transform is loaded into the back bank and multiplied in. */
void Xmtrx_MulTransform(const Transform *xf)
{
    Xmtrx_MulLoaded(xf, (XmtrxLoadFn)Xmtrx_LoadTransform);
}
