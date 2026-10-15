#include "game.h"

/* Returns the file name and extension of path (without the directory) in g_pathResult. */
char *Path_GetFileName(const char *path)
{
    char fname[PATH_MAX_LEN];
    char ext[PATH_MAX_LEN];

    Path_Split(path, NULL, NULL, fname, ext);
    Path_Make(g_pathResult, NULL, NULL, fname, ext);
    return g_pathResult;
}
