#include "game.h"

/* Reads a whole file into dst, at most max_size bytes, then closes it.
 * Returns the byte count read; if the read came up short, the result is adjusted to flag it. */
s32 File_LoadMax(const char *path, void *dst, s32 max_size)
{
    s32 size;
    FileHandle file;
    s32 read_len;
    s32 count;

    size = (s32)File_GetSize(path);
    if (size == 0) {
        return 0;
    }

    file = File_Open(path, FILE_MODE_READ);
    if (file == 0) {
        return 0;
    }

    if (size >= max_size) {
        read_len = max_size;
    } else {
        read_len = size;
    }

    count = File_Read(file, dst, (u32)read_len);

    if (g_fileFromHqr != 0) {
        HqrFs_Close(file);
        g_fileFromHqr = 0;
    } else if (g_fsUseGdrom != 0) {
        Fs_Close(file);
    } else {
        HostFile_Close(file);
    }

    if (count >= read_len) {
        if (size > max_size) {
            count = (s32)((u32)count - (u32)size);
        }
    } else if (count < size) {
        count = (s32)0x80000000u;
    }

    return count;
}
