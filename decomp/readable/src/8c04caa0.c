#include "game.h"

/* Returns the directory part of path with a trailing separator added, in g_pathResult. */
char *Path_GetDir(const char *path)
{
    char drive[8];
    char dir[PATH_MAX_LEN];
    char *result;
    u32 len;
    char last;

    result = g_pathResult;
    Path_Split(path, drive, dir, NULL, NULL);
    Path_Make(result, drive, dir, NULL, NULL);
    if (result[0] == '\0') {
        return result;
    }

    len = strlen(result);
    last = result[len - 1];
    if (last != '\\' && last != ':' && last != '/') {
        result[len] = '\\';
        result[len + 1] = '\0';
    }
    return result;
}
