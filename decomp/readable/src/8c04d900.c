#include "game.h"

/* Opens a file for reading. The path's directory is taken relative to the launcher directory when one is set,
 * then looked up (the current directory's record, or a cached one). Returns the handle, or 0. */
s32 Fs_Open(const char *path)
{
    char dir[PATH_MAX_LEN] = { 0 };
    char fname[PATH_MAX_LEN] = { 0 };
    char ext[PATH_MAX_LEN] = { 0 };
    FsDirRec *dirRec;
    GDFS file;

    Path_Split(path, NULL, dir, fname, ext);

    if (g_launcherDir[0] != '\0') {
        char dirCopy[PATH_MAX_LEN];
        const char *sep = g_strNullTexture + 0x69c;
        char *relDir;

        Shc_StrCpy(dirCopy, dir);
        relDir = strchr(dirCopy, ':');
        if (relDir == NULL) {
            relDir = dirCopy;
        }
        while (*relDir == '\\') {
            relDir++;
        }

        dir[0] = sep[0];
        dir[1] = sep[1];
        strcat(dir, g_launcherDir);
        strcat(dir, sep);
        strcat(dir, relDir);
    }

    if (dir[0] != '\0') {
        Path_MakeAbsolute(dir);
        if (Str_CompareNoCase(g_fsCurDir, g_pathResult) != 0) {
            dirRec = DirCache_Find(g_pathResult);
        } else {
            dirRec = g_fsCurDirRec;
        }
    } else {
        dirRec = g_fsCurDirRec;
    }

    if (dirRec == NULL) {
        return 0;
    }

    strcat(fname, ext);
    file = gdFsOpen(fname, (GDFS_DIRREC)dirRec);
    if (file != NULL) {
        g_fsBufPos = 0x800;
    }
    return (s32)(uintptr_t)file;
}
