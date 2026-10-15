#include "game.h"

/* Clears the directory-find cursor to -1 (no active find). */
s32 Fs_DirFindClose(void)
{
    g_findIndex = -1;
    return 0;
}
