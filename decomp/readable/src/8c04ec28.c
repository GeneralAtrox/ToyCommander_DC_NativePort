#include "game.h"

/* Reads the whole file at path into dst. Returns the number of bytes read, or 0
 * on failure. With an HQR archive mounted the archive is used instead. */
u32 File_Load(const char *path, void *dst)
{
    FileHandle file;
    u32 fileSize;
    u32 bytesRead;

    if (g_hqrMounted != 0) {
        return HqrFs_Load(path, dst);
    }
    fileSize = File_GetSize(path);
    if (fileSize == 0) {
        return 0;
    }
    file = File_Open(path, FILE_MODE_READ);
    if (file == 0) {
        return 0;
    }
    bytesRead = File_Read(file, dst, fileSize);
    if (g_fileFromHqr != 0) {
        HqrFs_Close(file);
        g_fileFromHqr = 0;
    } else if (g_fsUseGdrom == 0) {
        HostFile_Close(file);
    } else {
        Fs_Close(file);
    }
    return bytesRead;
}
