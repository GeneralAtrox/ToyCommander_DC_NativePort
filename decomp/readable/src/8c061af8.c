#include "game.h"

/* Scales the current transform by `scale` through Xmtrx_LoadScale, passing pass_r4 on to the loader. */
void Xmtrx_Scale(f32 scale, const void *pass_r4)
{
    sh4_set_fr(4, scale);
    Xmtrx_MulLoaded(pass_r4, (XmtrxLoadFn)Xmtrx_LoadScale);
}
