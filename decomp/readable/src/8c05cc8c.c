#include "game.h"

/* Lights each vertex of a polygon: the light function gives the vertex colour from its position and normal, and
 * the packed colour, with the material alpha, is appended to the scratch buffer. */
void MeshPoly_LightVertices(const MeshVertRef *verts, const f32 *uvs, s32 count)
{
    ColorRgbF color;
    const Vec3 *positions = g_meshPositions;
    const Vec3 *normals = g_meshNormals;
    MeshLightFn light = g_meshLightFn;
    u32 *colors = (u32 *)g_scratchCur;
    s32 i;

    (void)uvs;
    for (i = 0; i < count; i++) {
        const MeshVertRef *vert = &verts[i];
        u32 packed;

        light(&color, &positions[vert->pos], &normals[vert->normal]);
        packed = Color_PackRgb(&color);
        *colors = packed | g_materialAlphaArgb;
        colors++;
    }
    g_scratchCur = (u8 *)colors;
}
