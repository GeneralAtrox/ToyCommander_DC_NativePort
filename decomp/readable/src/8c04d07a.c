#include "game.h"

/* Length of the file in bytes: opened for reading, measured through the back end in use, then closed. */
u32 File_GetSize(const char *path)
{
    FileHandle file;
    u32 size;

    if (g_hqrMounted != 0) {
        return HqrFs_GetFileSize(path);
    }

    size = 0;
    file = File_Open(path, FILE_MODE_READ);
    if (file == 0) {
        return size;
    }

    if (g_fsUseGdrom != 0) {
        size = Fs_GetFileSize(file);
    } else if (g_fileFromHqr != 0) {
        size = HqrFs_Seek(file, 0, FILE_SEEK_END);
    } else {
        size = HostFile_Seek(file, 0, FILE_SEEK_END);
    }

    if (g_fileFromHqr != 0) {
        HqrFs_Close(file);
        g_fileFromHqr = 0;
        return size;
    }

    if (g_fsUseGdrom != 0) {
        Fs_Close(file);
    } else {
        HostFile_Close(file);
    }
    return size;
}
