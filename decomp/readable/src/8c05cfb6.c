#include "game.h"

/* Sums the scratch bytes the groups of a mesh need: 8 for a textured group drawn with the alternate light
 * (MATERIAL_VALUE30 on the current material), 4 for the others. Returns 0 when the mesh has no polygons. */
s32 MeshNode_GetScratchSize(const MeshNode *node)
{
    MeshIter iter = {0, 0};
    SpriteTexture *texture;
    u32 material_flags;
    s32 stride;

    MeshIter_Init(&iter, node->mesh);
    if (iter.polys_left == 0) {
        return 0;
    }

    g_meshScratchSize = 0;
    do {
        texture = Mesh_BeginGroup(iter.group);
        material_flags = g_curMaterial->flags;
        if (texture != NULL && (material_flags & MATERIAL_VALUE30) != 0u) {
            stride = 8;
        } else {
            stride = 4;
        }
        g_meshScratchStride = stride;
    } while (MeshIter_NextGroup(&iter, MeshPoly_CountScratch) != 0);

    return g_meshScratchSize;
}
