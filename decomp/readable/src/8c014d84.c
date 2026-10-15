#include "game.h"

/* Writes one textured vertex: position (z is depth), texture coordinates and the two colours. */
void PvrVertex_SendTex(f32 x, f32 y, f32 z, f32 u, f32 v, u32 base_argb, u32 offset_argb)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    uv.x = u;
    uv.y = v;

    /* 0xe0000000: the packed colour word the vertex is written with (the last argument). */
    PvrVertex_WriteTex(&vertex, &uv, base_argb, offset_argb, 0xe0000000u);
}
