#include "game.h"

/* Lights each vertex of a textured polygon with g_meshLightTexFn and appends its diffuse and specular colours to the
 * scratch buffer as two packed words (the specular one with g_materialAlphaArgb). */
void MeshPoly_LightVerticesTex2(const MeshVertRef *verts, const f32 *uvs, s32 count)
{
    const Vec3 *positions = g_meshPositions;
    const Vec3 *normals = g_meshNormals;
    MeshLightFn lightFn = g_meshLightTexFn;
    u32 *out = (u32 *)g_scratchCur;
    ColorRgbF colors[2];
    s32 i;

    (void)uvs;

    for (i = 0; i < count; i++) {
        u32 diffuse;
        u32 specular;

        lightFn(colors, &positions[verts[i].pos], &normals[verts[i].normal]);
        diffuse = Color_PackRgb(&colors[0]);
        specular = Color_PackRgb(&colors[1]);
        out[0] = diffuse;
        out[1] = specular | g_materialAlphaArgb;
        out += 2;
    }

    g_scratchCur = (u8 *)out;
}
