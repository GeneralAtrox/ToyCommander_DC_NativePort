#include "game.h"

/* Drops the cached directory tree and the current directory, retries the disc remount up to 50 times,
 * and if it succeeds rebuilds the directory cache from the path that follows g_strNullTexture. */
void Fs_Remount(void)
{
    DirCacheNode *cache;
    s32 remaining;
    s32 result;
    char *rootPath;

    cache = g_dirCache;
    DirCache_FreeList(cache);

    g_dirCache = 0;
    g_fsCurDir[0] = 0;
    g_fsCurDirRec = 0;

    remaining = 50;
    do {
        result = Gd_RemountDisc();
        remaining -= 1;
    } while (result != 0 && remaining > 0);

    if (result != 0) {
        return;
    }

    rootPath = (char *)((const char *)g_strNullTexture + 0x69c);
    DirCache_AddTree(rootPath);
    DirCache_ChangeDir(rootPath);
}
