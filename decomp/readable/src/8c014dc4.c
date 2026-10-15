#include "game.h"

/* Sends a textured vertex: the position (with zero depth word) and the texture coordinates go to
 * PvrVertex_WriteTex with the colours and the fixed pcw. */
void PvrVertex_SendTexEnd(f32 x, f32 y, f32 z, f32 u, f32 v, u32 base_argb, u32 offset_argb)
{
    TaVertexPos pos;
    Vec2 uv;

    pos.zero = 0.0f;
    pos.pos.x = x;
    pos.pos.y = y;
    pos.pos.z = z;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, base_argb, offset_argb, 0xf0000000u);
}
