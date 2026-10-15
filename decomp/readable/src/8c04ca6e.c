#include "game.h"

/* Returns the extension of path (from its last dot on), held in g_pathResult. */
char *Path_GetExt(const char *path)
{
    Path_Split(path, NULL, NULL, NULL, g_pathResult);
    return g_pathResult;
}
