#include "game.h"

/* Frees the current world's d8 buffer, if it has one, and clears its pointer and size. Returns 1 when a buffer
 * was freed, 0 when there was none. */
u32 World_FreeBufferD8(void)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);
    void *block = mem->buffer_d8;

    if (block == NULL) {
        return 0;
    }

    Mem_FreeAligned(block);

    /* The world pointer is read again after the call, as the original does. */
    mem = WORLD_MEMORY(g_world);
    mem->buffer_d8 = NULL;
    mem->buffer_d8_size = 0;
    return 1;
}
