#include "game.h"

/* Loads a file through a temporary buffer: the buffer is copied into dst and then freed.
 * Returns the global file size after the free, or 0 if the file could not be loaded. */
u32 HqrFs_Load(const char *name, void *dst)
{
    void *buffer = HqrFs_LoadMalloc(name);
    u32 size;

    if (buffer == 0) {
        return 0;
    }

    size = g_fileLoadSize;
    Mem_Copy(dst, buffer, size);
    Mem_FreeAligned(buffer);

    return g_fileLoadSize;
}
