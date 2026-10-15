#include "game.h"

/* Changes the current directory to path and returns 1 on success, 0 on failure. While g_fsUseGdrom is set, the
 * directory cache does the change. Otherwise path is copied to a local buffer; if the copy is longer than 2
 * characters and does not end in a separator, its last character is replaced by a backslash before the host
 * changes directory. */
s32 Fs_ChangeDir(const char *path)
{
    char dir[256];
    u32 length;
    char last;

    if (path == 0) {
        return 0;
    }
    if (g_fsUseGdrom != 0) {
        if (DirCache_ChangeDir((char *)path) != 0) {
            return 0;
        }
        return 1;
    }

    Shc_StrCpyUnaligned(dir, path, (u32)(uintptr_t)path);

    length = strlen(dir);
    if (length > 2) {
        length = strlen(dir);
        last = dir[length - 1];
        if (last != '\\' && last != '/') {
            dir[length - 1] = '\\';
            dir[length] = 0;
        }
    }

    if (Lib_HostChDir(dir) != 0) {
        return 0;
    }
    return 1;
}
