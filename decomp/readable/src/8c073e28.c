#include "game.h"

/* Writes one vertex of the frame strip at (x, y, z) with the given colour and parameter control word. */
static void write_frame_vertex(u32 argb, f32 x, f32 y, f32 z, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Draws the outline of the rectangle (x0, y0)-(x1, y1) at depth z as a strip of ten vertices. The corners are
 * snapped to whole pixels after growing by the global line width. Nothing is drawn when z's top two bits are set. */
void Lib_DrawRectFrame(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1, f32 z)
{
    const f32 lineWidth = g_lineWidth;
    const f32 border = lineWidth * 2.0f;
    const u32 zBits = *(u32 *)&z;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if ((zBits & 0xc0000000u) != 0u) {
        return;
    }

    if (x0 > x1) {
        Math_SwapF32(&x0, &x1);
    }
    if (y0 > y1) {
        Math_SwapF32(&y0, &y1);
    }

    x0 = x0 + lineWidth;
    y0 = y0 + lineWidth;
    x1 = x1 + lineWidth;
    y1 = y1 + lineWidth;

    x0 = floorf(x0 + 0.5f);
    y0 = floorf(y0 + 0.5f);
    x1 = floorf(x1 + 0.5f);
    y1 = floorf(y1 + 0.5f);

    left = x0 - border;
    top = y0 - border;
    right = x1 - border;
    bottom = y1 - border;

    write_frame_vertex(argb, left, top, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, x0, y0, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, x1, top, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, right, y0, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, x1, y1, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, right, bottom, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, left, y1, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, x0, bottom, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, left, top, z, PVR_PCW_VERTEX);
    write_frame_vertex(argb, x0, y0, z, PVR_PCW_VERTEX_END);
}
