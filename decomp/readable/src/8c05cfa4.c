#include "game.h"

/* Adds count * stride to the mesh scratch size counter. */
void MeshPoly_CountScratch(const MeshVertRef *verts, const f32 *uvs, s32 count)
{
    (void)verts;
    (void)uvs;
    g_meshScratchSize += count * g_meshScratchStride;
}
