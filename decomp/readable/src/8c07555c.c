#include "game.h"

/* Switches vertex writing to the opaque modifier list: the current write address is saved to the
 * list g_curListPtr points at, then the opaque modifier list's address becomes the write address. */
void Lib_VtxListSelectOpaqueMod(void)
{
    u32 write_addr = sh4_r(14);

    *g_curListPtr = write_addr;
    sh4_set_r(14, g_listPtrs.opaque_mod);
    g_curListPtr = &g_listPtrs.opaque_mod;
}
