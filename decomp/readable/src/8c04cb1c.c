#include "game.h"

/* Returns the directory part of path. */
char *Path_DirOf(const char *path)
{
    return Path_GetDir(path);
}
