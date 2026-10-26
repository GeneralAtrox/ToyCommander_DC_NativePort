#include "game.h"

/* Shared tail: multiplies the four column vectors by the loaded matrix, restores
 * fr12..fr15 from the caller's saved values, then jumps to the caller's return address. */
void Xmtrx_MulLoadedTail(XmtrxReturnFn ret, f32 saved_fr15, f32 saved_fr14, f32 saved_fr13, f32 saved_fr12)
{
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();

    sh4_set_fr(15, saved_fr15);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(13, saved_fr13);
    sh4_set_fr(12, saved_fr12);

    ret();
}
