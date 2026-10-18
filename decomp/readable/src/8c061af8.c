#include "game.h"

/* Scales the back-bank transform by `scale` through Xmtrx_LoadScale, using the shared MulLoaded tail. */
void Xmtrx_Scale(f32 scale, const void *pass_r4)
{
    /* Xmtrx_LoadScale reads its argument from fr4, which this function never writes otherwise. */
    sh4_set_fr(4, scale);
    Xmtrx_MulLoaded(pass_r4, (XmtrxLoadFn)Xmtrx_LoadScale, sh4_fr(12));
}
