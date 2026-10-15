#include "game.h"

/* Appends ext to path when path has no extension. Returns path. */
char *Path_AddDefaultExt(char *path, const char *ext)
{
    char drive[PATH_MAX_LEN];
    char dir[PATH_MAX_LEN];
    char fname[PATH_MAX_LEN];
    char path_ext[PATH_MAX_LEN];

    Path_Split(path, drive, dir, fname, path_ext);
    if (path_ext[0] == '\0') {
        Path_Make(path, drive, dir, fname, ext);
    }
    return path;
}
