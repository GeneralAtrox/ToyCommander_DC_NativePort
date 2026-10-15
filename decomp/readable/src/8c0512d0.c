#include "game.h"

/* Writes one corner of the strip: the vertex at (x, y) with the sprite depth, then its colour. */
static void Draw_RectStripVertex(u32 argb, f32 x, f32 y, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = g_spriteDepthNoAlpha;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Draws a quad as a four-vertex strip (top-left, top-right, bottom-left, bottom-right); the last
 * vertex carries the end-of-strip control word 0xf0000000. */
void Draw_RectStrip(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    Draw_RectStripVertex(argb, x0, y0, 0xe0000000u);
    Draw_RectStripVertex(argb, x1, y0, 0xe0000000u);
    Draw_RectStripVertex(argb, x0, y1, 0xe0000000u);
    Draw_RectStripVertex(argb, x1, y1, 0xf0000000u);
}
