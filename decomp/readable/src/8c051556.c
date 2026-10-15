#include "game.h"

/* Sends one corner of a rectangle: a vertex at (x, y) on the no-alpha sprite depth, with colour argb.
 * pcw is the vertex's para type: 0xe0000000 is a vertex, 0xf0000000 ends the strip. */
static void write_corner(f32 x, f32 y, u32 argb, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = g_spriteDepthNoAlpha;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Draws a Gouraud-shaded rectangle from (x0, y0) to (x1, y1) with one colour per corner, using the
 * no-depth sprite header. The corners go out as a strip: top-left, top-right, bottom-left, bottom-right. */
void Draw_GouraudRectNoDepth(u32 argb_tl, u32 argb_tr, u32 argb_br, u32 argb_bl, f32 x0, f32 y0, f32 x1, f32 y1)
{
    PvrPolyHeader *header = &g_pvrHeaders[5];

    PvrHeader_Submit(header);
    write_corner(x0, y0, argb_tl, 0xe0000000u);
    write_corner(x1, y0, argb_tr, 0xe0000000u);
    write_corner(x0, y1, argb_bl, 0xe0000000u);
    write_corner(x1, y1, argb_br, 0xf0000000u);
}
