#include "game.h"

/* Allocates the resource block and resets the carve pointers to its start.
 * Returns the requested size, or 0 if the allocation failed. */
s32 ResBuf_Init(s32 size)
{
    u8 *block;

    block = (u8 *)Mem_AllocAligned((u32)size);
    g_resBuf = block;
    if (block == 0) {
        return 0;
    }
    g_resBufCur = block;
    g_resBufEnd = block + size;
    return size;
}
