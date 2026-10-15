#include "game.h"

/* The callback the SDK's file loaders use. Each op works on the file the loader holds: the open file if
 * g_fileFromHqr is clear and the GDFS or the host file if it is set, depending on g_fsUseGdrom. */
u32 File_IoCallback(const char *path, FileHandle *file, void *buf, u32 *size, s32 op)
{
    FileHandle handle;
    u32 file_size;

    switch (op) {
    case FILE_IO_OPEN:
        handle = File_Open(path, FILE_MODE_READ);
        *file = handle;
        return (u32)handle;

    case FILE_IO_READ:
        return (u32)File_Read(*file, buf, *size);

    case FILE_IO_CLOSE:
        handle = *file;
        if (g_fileFromHqr != 0) {
            HqrFs_Close(handle);
            g_fileFromHqr = 0;
        } else if (handle != 0) {
            if (g_fsUseGdrom != 0) {
                Fs_Close(handle);
            } else {
                HostFile_Close(handle);
            }
        }
        return 1;

    case FILE_IO_SIZE:
        file_size = File_GetSize(path);
        *size = file_size;
        return file_size != 0 ? 1u : 0u;

    case FILE_IO_LOAD:
        return File_Load(path, buf) != 0 ? 1u : 0u;

    case FILE_IO_REWIND:
        handle = *file;
        if (g_fileFromHqr != 0) {
            return (u32)HqrFs_Seek(handle, 0, FILE_SEEK_SET);
        }
        if (g_fsUseGdrom == 0) {
            return (u32)HostFile_Seek(handle, 0, FILE_SEEK_SET);
        }
        return (u32)Fs_Seek(handle, 0, FILE_SEEK_SET);

    default:
        return 0;
    }
}
