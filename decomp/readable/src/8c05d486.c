#include "game.h"

/* Draws the modifier volume of a mesh node when the node has a mesh and MeshNode_ProjectFull succeeds.
 * Returns 1 when the volume was drawn, 0 otherwise. */
s32 MeshNode_TryDrawModVol(MeshNode *node)
{
    if (node->mesh == NULL) {
        return 0;
    }
    if (MeshNode_ProjectFull(node) == 0) {
        return 0;
    }
    MeshNode_DrawModVol(node);
    return 1;
}
