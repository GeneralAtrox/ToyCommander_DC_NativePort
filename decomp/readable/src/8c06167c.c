#include "game.h"

/* Multiplies the back matrix bank by the loaded transform: XMTRX = XMTRX * xf. */
void Xmtrx_MulTransform(const Transform *xf)
{
    Xmtrx_MulLoaded(xf, (XmtrxLoadFn)Xmtrx_LoadTransform, sh4_fr(12));
}
