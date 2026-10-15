#include "game.h"

/* Carves a 4-byte aligned block of `size` bytes off the front of the resource buffer.
 * Returns NULL, leaving the buffer unchanged, when the block would not fit before g_resBufEnd. */
void *ResBuf_Alloc(u32 size)
{
    u32 start = ((u32)(uintptr_t)g_resBufCur + 3u) & 0xfffffffcu;
    u32 next = size + start;

    if (next >= (u32)(uintptr_t)g_resBufEnd) {
        return 0;
    }
    g_resBufCur = (u8 *)(uintptr_t)next;
    return (void *)(uintptr_t)start;
}
