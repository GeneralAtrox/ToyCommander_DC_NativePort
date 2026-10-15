#include "game.h"

/* Pushes XMTRX onto the matrix stack: stores the 16 xf registers into a new entry
 * placed one XmtrxSaved below the current top, then moves the top down to it. */
void Xmtrx_Push(void)
{
    XmtrxSaved *entry;
    int i;

    entry = g_xmtrxStack - 1;
    for (i = 0; i < 8; i++) {
        entry->pair[i][0] = sh4_xf(14 - 2 * i);
        entry->pair[i][1] = sh4_xf(15 - 2 * i);
    }
    g_xmtrxStack = entry;
}
