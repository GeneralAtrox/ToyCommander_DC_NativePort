#include "game.h"

/* Returns the file-name part of path, stored in g_pathResult. */
char *Path_GetBaseName(const char *path)
{
    /* Only the file name is wanted, so drive, dir and ext are dropped. */
    Path_Split(path, 0, 0, g_pathResult, 0);
    return g_pathResult;
}
