#include "game.h"

/* Multiplies XMTRX by a scale matrix: Xmtrx_LoadScale reads the scale from fr4, which passes through untouched. */
void Xmtrx_Scale(f32 scale, const void *pass_r4)
{
    (void)scale;
    Xmtrx_MulLoaded(pass_r4, (XmtrxLoadFn)Xmtrx_LoadScale);
}
