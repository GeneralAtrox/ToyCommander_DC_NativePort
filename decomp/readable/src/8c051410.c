#include "game.h"

/* Writes one vertex of a rectangle strip. The vertex colour and the PCW are given by the caller. */
static void Draw_GouraudVertex(f32 x, f32 y, f32 z, u32 argb, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Submits the Gouraud polygon header, then queues the four corners of the rectangle as a strip:
   top-left, top-right, bottom-left and bottom-right. The last vertex ends the strip. */
void Draw_GouraudRect(u32 argb_tl, u32 argb_tr, u32 argb_br, u32 argb_bl, f32 x0, f32 y0, f32 x1, f32 y1, f32 z)
{
    PvrPolyHeader *header = &g_pvrHeaders[PVR_HEADER_GOURAUD];

    PvrHeader_Submit(header);
    Draw_GouraudVertex(x0, y0, z, argb_tl, 0xe0000000u);
    Draw_GouraudVertex(x1, y0, z, argb_tr, 0xe0000000u);
    Draw_GouraudVertex(x0, y1, z, argb_bl, 0xe0000000u);
    Draw_GouraudVertex(x1, y1, z, argb_br, 0xf0000000u);
}
