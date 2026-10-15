#include "game.h"

/* Checks each of the five PowerVR TA vertex lists for overflow, passing its current write address. */
void Pvr_CheckOverflows(void)
{
    Pvr_CheckListOverflow(g_listPtrs.opaque, 0);
    Pvr_CheckListOverflow(g_listPtrs.opaque_mod, 1);
    Pvr_CheckListOverflow(g_listPtrs.translucent, 2);
    Pvr_CheckListOverflow(g_listPtrs.trans_mod, 3);
    Pvr_CheckListOverflow(g_listPtrs.punch_through, 4);
}
