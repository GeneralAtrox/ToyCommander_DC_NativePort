#include "game.h"

/* Loads the directory 'path' into g_fsDirRec and returns its entry count,
   or 0 if the load failed. */
s32 Fs_LoadDirCount(const char *path)
{
    s32 result;

    result = gdFsLoadDir(path, (GDFS_DIRREC)g_fsDirRec);
    if (result == 0) {
        return g_fsDirRec->count;
    }
    return 0;
}
