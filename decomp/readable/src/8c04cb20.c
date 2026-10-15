#include "game.h"

/* Returns the file-name part of path (the text after the last directory separator). */
char *Path_FileNameOf(const char *path)
{
    return Path_GetFileName(path);
}
