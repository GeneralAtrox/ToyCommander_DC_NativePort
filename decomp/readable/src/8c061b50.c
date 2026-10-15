#include "game.h"

/* XMTRX = Xmtrx_LoadScaleXyz(scale) * XMTRX. */
void Xmtrx_PreScaleXyz(const Vec3 *scale)
{
    Xmtrx_PreMulLoaded(scale, (XmtrxLoadFn)Xmtrx_LoadScaleXyz);
}
