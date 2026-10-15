#include "game.h"

/* Makes path absolute and switches the GD-FS current directory to it.
 * Returns 0 on success (or if already current), -1 on failure. */
s32 DirCache_ChangeDir(char *path)
{
    FsDirRec *dirRec;

    if (path[0] != '\0') {
        Path_MakeAbsolute(path);
        if (Str_CompareNoCase(g_fsCurDir, g_pathResult) != 0) {
            dirRec = DirCache_Find(g_pathResult);
        } else {
            dirRec = g_fsCurDirRec;
        }
    } else {
        dirRec = g_fsCurDirRec;
    }

    if (dirRec == NULL) {
        return -1;
    }
    if (dirRec == g_fsCurDirRec) {
        return 0;
    }

    if (gdFsSetDir((GDFS_DIRREC)dirRec) != 0) {
        return -1;
    }

    g_fsCurDirRec = dirRec;
    Shc_StrCpyUnaligned(g_fsCurDir, g_pathResult, (u32)(uintptr_t)dirRec);
    return 0;
}
