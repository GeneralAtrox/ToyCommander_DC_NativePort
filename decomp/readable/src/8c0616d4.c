#include "game.h"

/* Sets XMTRX = xf * XMTRX: loads xf through Xmtrx_LoadTransform and multiplies it in from the left. */
void Xmtrx_PreMulTransform(const Transform *xf)
{
    Xmtrx_PreMulLoaded(xf, Xmtrx_LoadTransform, sh4_fr(12));
}
