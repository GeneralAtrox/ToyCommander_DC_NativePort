#include "game.h"

/* Sends one textured vertex: builds its position and texture coordinate on the stack and writes them
 * with PvrVertex_WriteTex, using the PCW 0xe0000000 (end of vertex). */
void PvrVertex_SendTexCopy(f32 x, f32 y, f32 z, f32 u, f32 v, u32 base_argb, u32 offset_argb)
{
    TaVertexPos pos;
    Vec2 uv;

    pos.zero = 0.0f;
    pos.pos.x = x;
    pos.pos.y = y;
    pos.pos.z = z;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, base_argb, offset_argb, 0xe0000000u);
}
