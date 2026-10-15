#include "game.h"

/* Advances the directory scan by one entry; returns -1 once the scan is exhausted. */
s32 Fs_DirFindNext(void *unused, FindData *out)
{
    s32 result;

    (void)unused;
    if (g_findIndex == -1) {
        return -1;
    }

    result = Fs_DirFindFrom(g_findIndex + 1, out);
    g_findIndex = result;

    if (result == -1) {
        return -1;
    }
    return 0;
}
