#include "game.h"

/* Replaces the extension of path with ext, rebuilding path in place from its drive, directory and file name. */
char *Path_SetExt(char *path, const char *ext)
{
    char drive[PATH_MAX_LEN];
    char dir[PATH_MAX_LEN];
    char fname[PATH_MAX_LEN];

    Path_Split(path, drive, dir, fname, NULL);
    Path_Make(path, drive, dir, fname, ext);
    return path;
}
