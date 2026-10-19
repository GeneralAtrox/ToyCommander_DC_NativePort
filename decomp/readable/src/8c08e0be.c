#include "game.h"

/* Frees the two movie sound buffers (if allocated) and clears their pointers. */
void Sdk_MovieSndStop(void)
{
    /* The two buffer pointers are unnamed 32-bit globals placed after g_movieFrameLag. */
    u32 *buffers = (u32 *)((u8 *)&g_movieFrameLag + 0xe1c);

    if (buffers[0] != 0u) {
        Mem_Free((void *)(uintptr_t)buffers[0]);
    }
    if (buffers[1] != 0u) {
        Mem_Free((void *)(uintptr_t)buffers[1]);
    }

    buffers[0] = 0u;
    buffers[1] = 0u;
}
