#include "game.h"

/* Premultiplies XMTRX by the inverse of xf: XMTRX = inverse(xf) * XMTRX. The accumulator in fr12 is passed
 * through Xmtrx_PreMulLoaded unchanged. */
void Xmtrx_PreMulInverseTransform(const Transform *xf)
{
    Xmtrx_PreMulLoaded(xf, (XmtrxLoadFn)Xmtrx_LoadInverseTransform, sh4_fr(12));
}
