#include "game.h"

/* Pops the top saved XMTRX and stores popped - XMTRX into the matrix (xf0..xf15). The caller's fr12..fr15 end up
 * in xf4..xf7 and in fr12..fr15, and the bank is left switched (FR = 1). */
void Xmtrx_PopRevSub(void)
{
    XmtrxSaved *top = g_xmtrxStack;
    f32 diff[16];
    f32 callerFr[4];
    int entryPair;
    int elem;
    int reg;
    int i;

    for (i = 0; i < 4; i++) {
        callerFr[i] = sh4_fr(12 + i);
    }

    /* Pair i of the entry holds xf(14 - 2i) and xf(15 - 2i). */
    for (entryPair = 0; entryPair < 8; entryPair++) {
        for (elem = 0; elem < 2; elem++) {
            reg = 14 - 2 * entryPair + elem;
            diff[reg] = top->pair[entryPair][elem] - sh4_xf(reg);
        }
    }

    for (reg = 8; reg < 16; reg++) {
        sh4_set_fr(reg, diff[reg]);
    }
    for (reg = 0; reg < 4; reg++) {
        sh4_set_fr(reg, diff[reg]);
    }
    for (i = 0; i < 4; i++) {
        sh4_set_fr(4 + i, callerFr[i]);
    }

    sh4_frchg();

    for (reg = 0; reg < 4; reg++) {
        sh4_set_fr(8 + reg, diff[reg]);
    }
    for (i = 0; i < 4; i++) {
        sh4_set_fr(12 + i, callerFr[i]);
    }

    g_xmtrxStack = top + 1;
}
