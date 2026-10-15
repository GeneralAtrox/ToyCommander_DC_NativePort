#include "game.h"

/* Allocates the current world's D8 buffer and resets its write position to the start. Returns the size, or 0
 * when the allocation fails. */
u32 World_InitBufferD8(u32 size)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);

    mem->buffer_d8 = (u8 *)Mem_AllocAligned(size);
    mem = WORLD_MEMORY(g_world);
    if (mem->buffer_d8 == 0) {
        return 0;
    }
    mem->buffer_d8_cur = mem->buffer_d8;
    mem->buffer_d8_size = size;
    return size;
}
