#include "game.h"

/* Frees the resource buffer block, if one is allocated, and clears the pointer. */
void ResBuf_Free(void)
{
    if (g_resBuf != 0) {
        Mem_FreeAligned(g_resBuf);
        g_resBuf = 0;
    }
}
