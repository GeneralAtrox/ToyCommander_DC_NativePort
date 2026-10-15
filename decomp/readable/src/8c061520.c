#include "game.h"

/* Pops the top saved matrix off the matrix stack into xf0-xf15 and moves the stack pointer up one entry. */
void Xmtrx_Pop(void)
{
    XmtrxSaved *top = g_xmtrxStack;
    int i;

    for (i = 0; i < 8; i++) {
        sh4_set_xf(14 - 2 * i, top->pair[i][0]);
        sh4_set_xf(15 - 2 * i, top->pair[i][1]);
    }

    g_xmtrxStack = top + 1;
}
