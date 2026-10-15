#include "game.h"

/* Draws a triangle as two vertices followed by the closing vertex, all at the sprite depth. */
void Lib_DrawTriangle(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2)
{
    Lib_DrawColorVertex(argb, x0, y0, g_spriteDepthNoAlpha);
    Lib_DrawColorVertex(argb, x1, y1, g_spriteDepthNoAlpha);
    Lib_DrawColorVertexEnd(argb, x2, y2, g_spriteDepthNoAlpha);
}
