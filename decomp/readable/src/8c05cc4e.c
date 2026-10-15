#include "game.h"

/* Looks up the node's mesh in g_modelCache. A null node has no mesh and gives 0. */
u32 MeshNode_GetCacheValue(const MeshNode *node)
{
    Mesh *mesh;

    if (node == 0) {
        return 0;
    }
    mesh = node->mesh;
    return Lib_CacheGetUserData(&g_modelCache, (s32)(uintptr_t)mesh);
}
