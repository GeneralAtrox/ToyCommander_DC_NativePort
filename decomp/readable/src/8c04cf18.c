#include "game.h"

/* Opens a file for the given FILE_MODE_*, through the GDFS, the HQR archives or the host back end. A -1 from
 * the host back end is reported as 0 (failed). */
FileHandle File_Open(const char *path, s32 mode)
{
    FileHandle handle = 0;
    s32 use_gdrom;

    g_fileFromHqr = 0;
    use_gdrom = g_fsUseGdrom;
    if (mode == FILE_MODE_READ) {
        if (g_hqrMounted == 0) {
            if (use_gdrom == 0) {
                handle = Lib_LowOpen(path, FILE_LOW_READ);
            } else {
                handle = Fs_Open(path);
            }
        } else {
            handle = HqrFs_Open(path);
            if (handle != 0) {
                g_fileFromHqr = 1;
            }
        }
    } else if (mode == FILE_MODE_WRITE) {
        if (use_gdrom == 0) {
            handle = Lib_LowOpen(path, FILE_LOW_WRITE);
        }
    } else if (mode == FILE_MODE_RDWR) {
        if (use_gdrom == 0) {
            handle = Lib_LowOpen(path, FILE_LOW_RDWR);
        }
    }

    if (g_fsUseGdrom == 0) {
        if (handle == -1) {
            handle = 0;
        }
    }
    return handle;
}
