#include "game.h"

/* Writes one vertex of the strip: its screen position and depth, the colour, and the parameter control word
 * (PVR_PCW_VERTEX, or PVR_PCW_VERTEX_END for the last vertex of the strip). */
static void write_strip_vertex(f32 x, f32 y, f32 depth, u32 argb, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = depth;
    sh4_set_r(14, sh4_r(14));
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Writes a six-vertex strip with the colour argb. Vertices 0..4 are ordinary strip vertices; the sixth
 * ends the strip. Each vertex is at its (x, y) with the depth of the no-alpha sprite layer. */
void Lib_DrawStrip6(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, f32 x5, f32 y5)
{
    f32 depth = g_spriteDepthNoAlpha;

    write_strip_vertex(x0, y0, depth, argb, PVR_PCW_VERTEX);
    write_strip_vertex(x1, y1, depth, argb, PVR_PCW_VERTEX);
    write_strip_vertex(x2, y2, depth, argb, PVR_PCW_VERTEX);
    write_strip_vertex(x3, y3, depth, argb, PVR_PCW_VERTEX);
    write_strip_vertex(x4, y4, depth, argb, PVR_PCW_VERTEX);
    write_strip_vertex(x5, y5, depth, argb, PVR_PCW_VERTEX_END);
}
