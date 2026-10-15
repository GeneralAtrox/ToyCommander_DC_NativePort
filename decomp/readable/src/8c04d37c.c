#include "game.h"

/* Loads the current directory and returns its entry count, or 0 if the load fails. */
s32 Fs_LoadDirCount(void)
{
    s32 result;

    result = gdFsLoadDir(0, (GDFS_DIRREC)g_fsDirRec);
    if (result != 0) {
        return 0;
    }
    return g_fsDirRec->count;
}
