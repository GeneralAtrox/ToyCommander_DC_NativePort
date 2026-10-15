#include "game.h"

/* Loads a whole VMU file into a newly allocated buffer. Returns the buffer, or 0 if the file size
 * is unknown, the allocation fails or the load fails (the buffer is freed again in that case). */
void *Vmu_LoadFileAlloc(s32 drive, const char *name, VmuProgressFn progress, VmuDoneFn done)
{
    s32 size;
    void *buffer;
    s32 loaded;

    size = Vmu_GetFileBytes(drive, name);
    if (size == 0) {
        return 0;
    }

    buffer = Mem_AllocAligned((u32)size);
    if (buffer == 0) {
        return 0;
    }

    loaded = Vmu_LoadFile(drive, name, buffer, progress, done);
    if (loaded != 0) {
        return buffer;
    }

    Mem_FreeAligned(buffer);
    return 0;
}
