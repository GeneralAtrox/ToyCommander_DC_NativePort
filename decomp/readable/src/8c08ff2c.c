#include "game.h"

/* Draws a four-vertex strip of one colour. Every vertex uses the no-alpha sprite depth. */
void Lib_DrawStrip4(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3)
{
    TaVertexPos vertex;
    u32 vertex_pcw;

    vertex_pcw = 0xe0000000u; /* PVR parameter type 7: a vertex */

    vertex.zero = 0.0f;
    vertex.pos.x = x0;
    vertex.pos.y = y0;
    vertex.pos.z = g_spriteDepthNoAlpha;

    sh4_set_r(14, sh4_r(14));
    PvrVertex_WriteColor(&vertex, argb, vertex_pcw);

    Lib_TaPosSet(&vertex, x1, y1, g_spriteDepthNoAlpha);

    sh4_set_r(14, sh4_r(14));
    PvrVertex_WriteColor(&vertex, argb, vertex_pcw);

    sh4_set_r(14, sh4_r(14));
    Lib_DrawColorVertex(argb, x3, y3, g_spriteDepthNoAlpha);

    sh4_set_r(14, sh4_r(14));
    Lib_DrawColorVertexEnd(argb, x2, y2, g_spriteDepthNoAlpha);
}
