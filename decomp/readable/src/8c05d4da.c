#include "game.h"

/* Scratch memory needed by a mesh node: the sum of its three size parts. */
s32 MeshNode_GetTotalScratchSize(const MeshNode *node)
{
    s32 scratchA;
    s32 shapesSize;
    s32 scratchSize;

    scratchA = MeshNode_GetScratchSizeA(node);
    shapesSize = MeshNode_GetShapesSize(node);
    scratchSize = MeshNode_GetScratchSize(node);

    return scratchA + shapesSize + scratchSize;
}
