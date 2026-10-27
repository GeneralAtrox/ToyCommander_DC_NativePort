#include "game.h"

/* Writes one diamond vertex at (px, py); its depth is g_spriteDepthNoAlpha. */
static void WriteDiamondVertex(TaVertexPos *vertex, u32 argb, f32 px, f32 py, u32 pcw)
{
    vertex->zero = 0.0f;
    vertex->pos.x = px;
    vertex->pos.y = py;
    vertex->pos.z = g_spriteDepthNoAlpha;
    PvrVertex_WriteColor(vertex, argb, pcw);
}

/* Draws a diamond inside the box (x0, y0)-(x1, y1) as a four-vertex TA strip, one vertex per side. */
void Lib_DrawDiamond(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    struct {
        TaVertexPos vertex;
        u32 saved_r10;
        u32 saved_r11;
        u32 saved_r12;
        u32 saved_r13;
    } frame;
    f32 midX;
    f32 midY;

    frame.saved_r13 = sh4_r(13);
    frame.saved_r12 = sh4_r(12);
    frame.saved_r11 = sh4_r(11);
    frame.saved_r10 = sh4_r(10);

    midX = sh4_fmac(0.5f, x1 - x0, x0);
    midY = sh4_fmac(0.5f, y1 - y0, y0);

    WriteDiamondVertex(&frame.vertex, argb, x0 + 3.0f, midY, PVR_PCW_VERTEX);
    WriteDiamondVertex(&frame.vertex, argb, midX, y0 + 3.0f, PVR_PCW_VERTEX);
    WriteDiamondVertex(&frame.vertex, argb, midX, y1 - 2.0f, PVR_PCW_VERTEX);
    WriteDiamondVertex(&frame.vertex, argb, x1 - 2.0f, midY, PVR_PCW_VERTEX_END);
}
