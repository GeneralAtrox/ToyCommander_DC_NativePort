#include "game.h"

/* Writes size bytes from src to a new file at path, then closes it.
 * Returns 1 only if the write reported exactly size bytes (0 if the open failed and size != 0). */
u32 File_Save(const char *path, const void *src, s32 size)
{
    FileHandle file;
    u32 written;

    written = 0;
    file = File_Open(path, FILE_MODE_WRITE);
    if (file != 0) {
        written = (u32)File_Write(file, src, (u32)size);
        if (g_fileFromHqr != 0) {
            HqrFs_Close(file);
            g_fileFromHqr = 0;
        } else if (g_fsUseGdrom != 0) {
            Fs_Close(file);
        } else {
            HostFile_Close(file);
        }
    }
    return (written == (u32)size) ? 1u : 0u;
}
