#include "game.h"

/* Opens a movie file and binds it to the given reader (if any).
   Returns the file handle, or NULL on failure. */
void *Sdk_MovieFileOpen(const char *path, void *reader)
{
    u32 file;

    file = (u32)Lib_MovieOpenStreamSlot((void *)path);
    if (file == 0) {
        return 0;
    }

    if (Lib_MovieOpenAvi((void *)(uintptr_t)file, (void *)reader) < 0) {
        Sdk_MovieFileClose((void *)(uintptr_t)file);
        return 0;
    }

    if (reader != 0) {
        Gd_FileAttachReader((s32)file, (u32)(uintptr_t)reader);
    }
    return (void *)(uintptr_t)file;
}
