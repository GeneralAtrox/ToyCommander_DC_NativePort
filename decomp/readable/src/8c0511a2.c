#include "game.h"

/* Writes one corner of the quad: a vertex at (x, y, depth) with its colour and PCW word. */
static void write_corner(f32 x, f32 y, f32 depth, u32 argb, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = depth;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Emits a flat-coloured rectangle as four vertices: top-left, top-right, bottom-left, bottom-right.
 * The last vertex carries the end-of-strip PCW. */
void Draw_FlatRect(u32 argb, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth)
{
    write_corner(x0, y0, depth, argb, 0xe0000000u);
    write_corner(x1, y0, depth, argb, 0xe0000000u);
    write_corner(x0, y1, depth, argb, 0xe0000000u);
    write_corner(x1, y1, depth, argb, 0xf0000000u);
}
