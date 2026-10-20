#include "game.h"

/* Bytes of scratch a node needs for its posed joints: one MESH_ITEM_18_SIZE item per mesh joint. */
s32 MeshNode_GetScratchSizeA(const MeshNode *node)
{
    const Mesh *mesh = node->mesh;

    return mesh->count_18 * MESH_ITEM_18_SIZE;
}
