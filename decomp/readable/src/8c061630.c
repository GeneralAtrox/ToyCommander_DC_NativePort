#include "game.h"

/* Runs a loader into the XMTRX back bank, then multiplies the bank by the loaded matrix. The accumulator
 * registers fr12..fr15 are saved around the loader and restored afterwards. */
void Xmtrx_MulLoaded(const void *arg, XmtrxLoadFn load, f32 saved_fr12)
{
    f32 saved_fr13;
    f32 saved_fr14;
    f32 saved_fr15;

    saved_fr13 = sh4_fr(13);
    saved_fr14 = sh4_fr(14);
    saved_fr15 = sh4_fr(15);

    sh4_frchg();
    load(arg);
    sh4_frchg();

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();

    sh4_set_fr(15, saved_fr15);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(13, saved_fr13);
    sh4_set_fr(12, saved_fr12);
}
