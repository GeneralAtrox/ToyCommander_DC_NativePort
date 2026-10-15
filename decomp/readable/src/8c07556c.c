#include "game.h"

/* Saves the current list's TA write address (r14) into the list selected so far, then selects the
 * translucent modifier list and makes its write address the current one. */
void Lib_VtxListSelectTransMod(void)
{
    u32 *curList = g_curListPtr;

    *curList = sh4_r(14);
    sh4_set_r(14, g_listPtrs.trans_mod);
    g_curListPtr = &g_listPtrs.trans_mod;
}
