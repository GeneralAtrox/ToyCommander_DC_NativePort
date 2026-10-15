#include "game.h"

/* Frees the world's buffer_e4 block and clears its pointers. Returns 0 when there is none. */
u32 World_FreeBufferE4(void)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);
    u8 *buffer = mem->buffer_e4;

    if (buffer == NULL) {
        return 0;
    }

    Mem_FreeAligned(buffer);

    mem = WORLD_MEMORY(g_world);
    mem->buffer_e4 = NULL;
    mem->buffer_e4_cur = NULL;
    return 1;
}
