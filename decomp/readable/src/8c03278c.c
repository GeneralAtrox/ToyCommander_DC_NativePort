#include "game.h"

/* Frees the scene list buffer, if one is allocated, and clears the pointer. */
void SceneList_Free(void)
{
    char *block;

    block = g_sceneListBuf;
    if (block != 0) {
        Mem_FreeAligned(block);
        g_sceneListBuf = 0;
    }
}
