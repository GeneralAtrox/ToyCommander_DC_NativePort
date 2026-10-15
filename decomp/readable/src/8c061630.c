#include "game.h"

/* Runs a loader on the back FPU bank, then multiplies XMTRX by the matrix it loaded. The loader fills the
 * bank it swaps to; the three high registers are kept aside across the swap and restored afterwards. */
void Xmtrx_MulLoaded(const void *arg, XmtrxLoadFn load)
{
    f32 saved15 = sh4_fr(15);
    f32 saved14 = sh4_fr(14);
    f32 saved13 = sh4_fr(13);

    sh4_frchg();
    load(arg);
    sh4_frchg();

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();

    sh4_set_fr(15, saved15);
    sh4_set_fr(14, saved14);
    sh4_set_fr(13, saved13);
    /* fr12 is not saved: it comes back as the zero word the original reads from the caller's stack slot. */
    sh4_set_fr(12, 0.0f);
}
