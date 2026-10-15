#include "game.h"

/* Ends the current TA vertex list (saves its write address) and switches writing to the punch-through list. */
void Lib_VtxListSelectPunchThrough(void)
{
    u32 *prevListPtr = g_curListPtr;
    u32 *punchThroughPtr = &g_listPtrs.punch_through;
    u32 writeAddr = sh4_r(14);

    *prevListPtr = writeAddr;
    sh4_set_r(14, g_listPtrs.punch_through);
    g_curListPtr = punchThroughPtr;
}
