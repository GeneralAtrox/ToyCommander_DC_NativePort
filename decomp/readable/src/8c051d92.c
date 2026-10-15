#include "game.h"

/* Adds one vertex of the rectangle to the TA strip: its position, then its colour. */
static void Draw_FillRect_Vertex(TaVertexPos *vertex, f32 x, f32 y, u32 argb, u32 pcw)
{
    const f32 z = 9.9999994e-08f;

    TaVertex_SetPos(vertex, x, y, z);
    PvrVertex_WriteColor(vertex, argb, pcw);
}

/* Draws a filled rectangle as a four-vertex strip, using the rectangle's header in g_pvrHeaders. */
void Draw_FillRect(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    TaVertexPos vertex;

    PvrHeader_Submit(&g_pvrHeaders[4]);

    Draw_FillRect_Vertex(&vertex, x0, y0, argb, PVR_PCW_VERTEX);
    Draw_FillRect_Vertex(&vertex, x1, y0, argb, PVR_PCW_VERTEX);
    Draw_FillRect_Vertex(&vertex, x0, y1, argb, PVR_PCW_VERTEX);
    Draw_FillRect_Vertex(&vertex, x1, y1, argb, PVR_PCW_VERTEX_END);
}
