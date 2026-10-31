#include "game.h"

/* Closes a movie file: stops it if it is still playing (state 2), then either hands it to the active
 * streaming system (when one is installed and running) or frees it directly. */
void Sdk_MovieFileClose(void *file)
{
    u32 *stream;

    if (*(u32 *)((u8 *)file + 0x70) == 2u) {
        Lib_FileRelease((void *)(uintptr_t)((s32)(uintptr_t)file));
    }

    /* The word after g_libGripIconPvr (+0x288) points to the stream system. */
    stream = *(u32 **)(g_libGripIconPvr + 0x288);
    if (stream != NULL && *stream != 0u) {
        Lib_MemFill((void *)file, 0u, 2000u);
        return;
    }

    Mem_Free(file);
}
