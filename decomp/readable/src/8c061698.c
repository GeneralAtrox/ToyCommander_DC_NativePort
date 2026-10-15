#include "game.h"

/* Runs a loader that fills the other FPU bank, then multiplies the matrix by it: XMTRX = loaded * XMTRX.
 * The loader is called with the frame's FPU bank swapped, and the fr13..fr15 values are kept across it. */
void Xmtrx_PreMulLoaded(const void *arg, XmtrxLoadFn load)
{
    f32 saved_fr13;
    f32 saved_fr14;
    f32 saved_fr15;

    saved_fr13 = sh4_fr(13);
    saved_fr14 = sh4_fr(14);
    saved_fr15 = sh4_fr(15);

    sh4_frchg();
    load(arg);

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();

    sh4_set_fr(15, saved_fr15);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(13, saved_fr13);
    /* The original's fourth restore pops the word above this frame (the stack top), which is 0 here. */
    sh4_set_fr(12, 0.0f);
}
