#include "game.h"

/* Starts a directory search for pattern: picks the directory record for the pattern's directory part, saves
 * the pattern for later matching, then returns the first matching entry from Fs_DirFindFrom. */
s32 Fs_DirFindFirst(const char *pattern, FindData *out)
{
    char *dir;
    FsDirRec *dirRec;
    s32 index;

    if (g_findIndex != -1) {
        return -1;
    }
    dir = Path_GetDir(pattern);
    if (dir[0] == '\0') {
        dirRec = g_fsCurDirRec;
    } else {
        Path_MakeAbsolute(dir);
        if (Str_CompareNoCase(g_fsCurDir, g_pathResult) != 0) {
            dirRec = DirCache_Find(g_pathResult);
        } else {
            dirRec = g_fsCurDirRec;
        }
    }
    g_findDirRec = dirRec;
    if (dirRec == NULL) {
        return -1;
    }
    Shc_StrCpyUnaligned(g_findPattern, pattern, (u32)(uintptr_t)dirRec);
    g_findPatternExt = strchr(g_findPattern, '.');
    index = Fs_DirFindFrom(0, out);
    g_findIndex = index;
    return index;
}
