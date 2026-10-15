#include "game.h"

/* Size in bytes of an open file, or 0 when the handle is null or the query fails. */
u32 Fs_GetFileSize(FileHandle file)
{
    s32 size = 0;

    if (file == 0) {
        return 0u;
    }
    if (gdFsGetFileSize((GDFS)(uintptr_t)file, &size) == 0) {
        return 0u;
    }
    return (u32)size;
}
