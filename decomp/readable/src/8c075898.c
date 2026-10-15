#include "game.h"

/* Stores a 32-bit word at byte offset `offset` of the TA buffer. */
static void Ta_StoreU32(u8 *buf, u32 offset, u32 value)
{
    *(u32 *)(buf + offset) = value;
}

/* Stores a float at byte offset `offset` of the TA buffer. */
static void Ta_StoreF32(u8 *buf, u32 offset, f32 value)
{
    *(f32 *)(buf + offset) = value;
}

/* Emits a textured quad into the TA buffer at r14. Four vertices sit 0x40 apart from the buffer start, each with
 * PCW, x, y, z, u, v words (the last one ends the strip); the colour block follows at 0xe0. Only the words listed
 * are written; the rest of the buffer keeps its contents. r14 moves on by 0x100. */
void Lib_VtxEmitTexQuad(const f32 *xy4, const f32 *rgb, const f32 *uvRect, f32 z)
{
    u32 bufAddr = sh4_r(14);
    u8 *buf = (u8 *)(uintptr_t)bufAddr;
    f32 spriteParam = g_spriteParamB;
    f32 rgb0 = rgb[0];
    f32 rgb1 = rgb[1];
    f32 rgb2 = rgb[2];
    f32 uv0 = uvRect[0];
    f32 uv1 = uvRect[1];
    f32 uv2 = uvRect[2];
    f32 uv3 = uvRect[3];
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 y3;

    sh4_fschg();

    Ta_StoreF32(buf, 0xe0, spriteParam);
    Ta_StoreF32(buf, 0xe4, rgb0);
    Ta_StoreF32(buf, 0xe8, rgb1);
    Ta_StoreF32(buf, 0xec, rgb2);
    Ta_StoreF32(buf, 0xf0, 0.0f);
    Ta_StoreF32(buf, 0xf4, 0.0f);
    Ta_StoreF32(buf, 0xf8, 0.0f);
    Ta_StoreF32(buf, 0xfc, 0.0f);

    x0 = xy4[0];
    y0 = xy4[1];
    x1 = xy4[2];
    y1 = xy4[3];
    x2 = xy4[4];
    y2 = xy4[5];
    x3 = xy4[6];
    y3 = xy4[7];

    Ta_StoreU32(buf, 0xc0, PVR_PCW_VERTEX_END);
    Ta_StoreF32(buf, 0xc4, x3);
    Ta_StoreF32(buf, 0xc8, y3);
    Ta_StoreF32(buf, 0xcc, z);
    Ta_StoreF32(buf, 0xd0, uv2);
    Ta_StoreF32(buf, 0xd4, uv3);

    sh4_fschg();

    Ta_StoreU32(buf, 0x80, PVR_PCW_VERTEX);
    Ta_StoreF32(buf, 0x84, x2);
    Ta_StoreF32(buf, 0x88, y2);
    Ta_StoreF32(buf, 0x94, uv1);

    Ta_StoreU32(buf, 0x40, PVR_PCW_VERTEX);
    Ta_StoreF32(buf, 0x44, x1);
    Ta_StoreF32(buf, 0x48, y1);
    Ta_StoreF32(buf, 0x50, uv0);
    Ta_StoreF32(buf, 0x54, uv3);

    Ta_StoreU32(buf, 0x00, PVR_PCW_VERTEX);
    Ta_StoreF32(buf, 0x04, x0);
    Ta_StoreF32(buf, 0x08, y0);
    Ta_StoreF32(buf, 0x14, uv1);

    sh4_set_r(14, bufAddr + 0x100);
    sh4_set_fr(0, x0);
    sh4_set_fr(1, y0);
    sh4_set_fr(2, x1);
    sh4_set_fr(3, y1);
    sh4_set_fr(4, x2);
    sh4_set_fr(5, y2);
    sh4_set_fr(6, x3);
    sh4_set_fr(7, y3);
    sh4_set_fr(8, uv0);
    sh4_set_fr(9, uv1);
    sh4_set_fr(10, uv2);
    sh4_set_fr(11, uv3);
}
