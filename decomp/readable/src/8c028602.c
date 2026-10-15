#include "game.h"

/* Writes one textured vertex: its position (zero w, x, y, z) and its texture coordinates, with the
 * packed colours, through PvrVertex_WriteTex. The vertex and uv live only for the call. */
void Menu_WriteTexVertexEnd(f32 x, f32 y, f32 z, f32 u, f32 v, u32 base_argb, u32 offset_argb)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    uv.x = u;
    uv.y = v;

    PvrVertex_WriteTex(&vertex, &uv, base_argb, offset_argb, 0xf0000000u);
}
