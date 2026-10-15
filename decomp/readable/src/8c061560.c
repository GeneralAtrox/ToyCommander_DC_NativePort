#include "game.h"

/* Swaps the top of the XMTRX stack with the current xf0..xf15. fr12..fr15 are kept
 * across the swap and restored at the end. */
void Xmtrx_SwapTop(void)
{
    XmtrxSaved *top;
    f32 keep12;
    f32 keep13;
    f32 keep14;
    f32 keep15;
    s32 i;

    sh4_fschg();
    top = g_xmtrxStack;

    keep12 = sh4_fr(12);
    keep13 = sh4_fr(13);
    keep14 = sh4_fr(14);
    keep15 = sh4_fr(15);

    for (i = 0; i < 8; i++) {
        sh4_set_fr(14 - 2 * i, top->pair[i][0]);
        sh4_set_fr(15 - 2 * i, top->pair[i][1]);
    }

    sh4_frchg();

    for (i = 7; i >= 0; i--) {
        top->pair[i][0] = sh4_fr(14 - 2 * i);
        top->pair[i][1] = sh4_fr(15 - 2 * i);
    }

    sh4_set_fr(14, keep14);
    sh4_set_fr(15, keep15);
    sh4_set_fr(12, keep12);
    sh4_set_fr(13, keep13);
    sh4_fschg();
}
