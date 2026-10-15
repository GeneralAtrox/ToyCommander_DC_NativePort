#include "game.h"

/* Updates and draws a mesh node with the shared world's scratch heap as the scratch cursor; the caller's
 * cursor is restored afterwards. */
void MeshNode_DrawShared(MeshNode *node, JointPose *poses)
{
    u8 *savedScratch;

    savedScratch = g_scratchCur;
    g_scratchCur = g_sharedWorld.mem.heap;

    MeshNode_Update(node, (u32)(uintptr_t)poses, MESH_UPDATE_A | MESH_UPDATE_C);
    MeshNode_Draw(node, 0);

    g_scratchCur = savedScratch;
}
