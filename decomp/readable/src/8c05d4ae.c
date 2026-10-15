#include "game.h"

/* Updates a node inside a scratch mark whose cursor is the static scratch area, then runs MeshNode_Draw on it. */
void MeshNode_UpdateInStaticScratch(MeshNode *node, u32 arg)
{
    Scratch_Mark();
    g_scratchCur = g_scratchStatic;

    MeshNode_Update(node, arg, 7);
    Scratch_Release();

    MeshNode_Draw((MeshNode *)(uintptr_t)((s32)(uintptr_t)node), 0);
}
