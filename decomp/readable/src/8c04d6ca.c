#include "game.h"

/* Frees the directory cache list and clears its head pointer, then finishes the GD filesystem. */
void Fs_Shutdown(void)
{
    DirCache_FreeList(g_dirCache);
    g_dirCache = 0;
    gdFsFinish();
}
