#include "game.h"

/* Lights each vertex of a textured polygon with g_meshLightTexFn, packs the colour, ORs in the material alpha
 * and appends the words to the scratch buffer. uvs is not used. */
void MeshPoly_LightVerticesTex(const MeshVertRef *verts, const f32 *uvs, s32 count)
{
    const Vec3 *positions = g_meshPositions;
    const Vec3 *normals = g_meshNormals;
    MeshLightFn lightFn = g_meshLightTexFn;
    u32 alphaArgb = g_materialAlphaArgb;
    u32 *out = (u32 *)g_scratchCur;
    ColorRgbF colors[2];
    s32 i;

    (void)uvs;

    for (i = 0; i < count; i++) {
        lightFn(&colors[0], &positions[verts[i].pos], &normals[verts[i].normal]);
        *out = Color_PackRgb(&colors[1]) | alphaArgb;
        out++;
    }

    g_scratchCur = (u8 *)out;
}
