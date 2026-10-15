#include "game.h"

/* Builds a textured vertex from a position and texture coordinates and writes it to the PVR vertex stream.
 * 0xe0000000 is the parameter control word of a vertex. */
void Menu_WriteTexVertex(f32 x, f32 y, f32 z, f32 u, f32 v, u32 base_argb, u32 offset_argb)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&vertex, &uv, base_argb, offset_argb, 0xe0000000u);
}
