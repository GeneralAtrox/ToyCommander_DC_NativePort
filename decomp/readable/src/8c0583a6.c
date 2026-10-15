#include "game.h"

/* Writes one textured PVR vertex at the vertex buffer pointer in r14 and advances r14 past it.
 * Words: 0x00 PCW, 0x04..0x0c position, 0x10..0x14 uv, 0x18 base colour, 0x1c offset colour.
 * Every value is copied as its bits; the inputs are all read before the words they might overlap are written. */
void PvrVertex_WriteTex(const TaVertexPos *v, const Vec2 *uv, u32 base_argb, u32 offset_argb, u32 pcw)
{
    const u32 *uv_words = (const u32 *)uv;
    const u32 *pos_words = (const u32 *)&v->pos;
    u32 vertex_addr;
    u8 *vertex;
    u32 uv_u;
    u32 uv_v;
    u32 pos_x;
    u32 pos_y;
    u32 pos_z;

    vertex_addr = sh4_r(14);
    sh4_set_r(14, vertex_addr + PVR_VERTEX_SIZE);
    vertex = (u8 *)(uintptr_t)vertex_addr;

    *(u32 *)(vertex + 0x1c) = offset_argb;
    *(u32 *)(vertex + 0x18) = base_argb;

    uv_u = uv_words[0];
    uv_v = uv_words[1];
    *(u32 *)(vertex + 0x14) = uv_v;
    *(u32 *)(vertex + 0x10) = uv_u;

    pos_x = pos_words[0];
    pos_y = pos_words[1];
    pos_z = pos_words[2];
    *(u32 *)(vertex + 0x0c) = pos_z;
    *(u32 *)(vertex + 0x08) = pos_y;
    *(u32 *)(vertex + 0x04) = pos_x;

    *(u32 *)(vertex + 0x00) = pcw;
}
