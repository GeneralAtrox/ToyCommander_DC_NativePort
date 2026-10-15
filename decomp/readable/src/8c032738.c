#include "game.h"

/* Reads the scene list file into g_sceneTable and allocates the language text buffer.
 * Returns 0 when the list could not be read; otherwise the combined size of both buffers. */
u32 SceneList_Load(void)
{
    if (!TextTable_Load(g_strSceneListName, &g_sceneListBuf, g_sceneTable, SCENE_LIST_BUF_SIZE, SCENE_LIST_MAX)) {
        return 0;
    }

    g_textBuf = Mem_AllocAligned(TEXT_BUF_SIZE);
    return SCENE_LIST_BUF_SIZE + TEXT_BUF_SIZE;
}
