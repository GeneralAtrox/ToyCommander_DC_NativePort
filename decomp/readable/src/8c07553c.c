#include "game.h"

/* Saves the write address of the list being written into the list that is current, then makes the translucent
 * list the current one: r14 takes its address and g_curListPtr points at its field. */
void Lib_VtxListSelectTranslucent(void)
{
    *g_curListPtr = sh4_r(14);
    sh4_set_r(14, g_listPtrs.translucent);
    g_curListPtr = &g_listPtrs.translucent;
}
