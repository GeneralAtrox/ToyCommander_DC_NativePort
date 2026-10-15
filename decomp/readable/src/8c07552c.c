#include "game.h"

/* Saves the current TA write address into the list being left, then switches
 * to the opaque list and makes its write address current. */
void Lib_VtxListSelectOpaque(void)
{
    u32 writeAddr = sh4_r(14);

    *g_curListPtr = writeAddr;
    g_curListPtr = &g_listPtrs.opaque;
    sh4_set_r(14, g_listPtrs.opaque);
}
