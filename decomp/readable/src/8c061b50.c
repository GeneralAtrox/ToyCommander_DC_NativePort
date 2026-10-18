#include "game.h"

/* Pre-multiplies XMTRX by the scale matrix built by Xmtrx_LoadScaleXyz. */
void Xmtrx_PreScaleXyz(const Vec3 *scale)
{
    Xmtrx_PreMulLoaded(scale, (XmtrxLoadFn)Xmtrx_LoadScaleXyz, sh4_fr(12));
}
