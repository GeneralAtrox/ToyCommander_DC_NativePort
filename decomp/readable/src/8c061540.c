#include "game.h"

/* Loads the top saved XMTRX into XMTRX (xf0..xf15) without popping it, and returns the
 * address just past that entry. */
const XmtrxSaved *Xmtrx_LoadTop(void)
{
    const XmtrxSaved *top = g_xmtrxStack;
    s32 i;

    for (i = 0; i < 8; i++) {
        sh4_set_xf(14 - 2 * i, top->pair[i][0]);
        sh4_set_xf(15 - 2 * i, top->pair[i][1]);
    }

    return top + 1;
}
