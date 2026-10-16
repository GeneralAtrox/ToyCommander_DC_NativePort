#include "game.h"

/* Writes a 0x40-byte block at the output pointer (r14) and advances r14 past it. The first 0x20 bytes take the
 * vertex word and record words from param_2 + 4 and the texture coordinates at the end of the 32-byte record at
 * param_3; the next 0x20 bytes take g_vtxAlpha, the colour and the position of that record. Words 0x18..0x1f
 * are not written. All inputs are read before the first store, since the block may overlap param_3. */
void fn_8c0757c8(s32 param_2, u32 param_3)
{
    u32 base;
    u8 *out;
    const u8 *record;
    const Vec3 *position;
    const ColorRgbF *colour;
    f32 position_x;
    f32 position_y;
    f32 position_z;
    f32 colour_r;
    f32 colour_g;
    f32 colour_b;
    f32 tex_u;
    f32 tex_v;
    u32 record_word;
    f32 record_a;
    f32 record_b;
    f32 alpha;
    f32 leftover;

    base = sh4_r(14);
    out = (u8 *)(uintptr_t)base;
    alpha = g_vtxAlpha;
    record = (const u8 *)(uintptr_t)((u32)param_2 + 4u);
    record_word = *(const u32 *)record;
    record_a = *(const f32 *)(record + 4);
    record_b = *(const f32 *)(record + 8);
    position = (const Vec3 *)(uintptr_t)param_3;
    position_x = position->x;
    position_y = position->y;
    position_z = position->z;
    colour = (const ColorRgbF *)(uintptr_t)(param_3 + 12u);
    colour_r = colour->r;
    colour_g = colour->g;
    colour_b = colour->b;
    tex_u = *(const f32 *)(uintptr_t)(param_3 + 24u);
    tex_v = *(const f32 *)(uintptr_t)(param_3 + 28u);
    /* fr4 is never loaded by the original: the stored word is the value the caller left in it */
    leftover = sh4_fr(4);
    sh4_set_fr(0, alpha);
    sh4_set_fr(1, colour_r);
    sh4_set_fr(2, colour_g);
    sh4_set_fr(3, colour_b);
    sh4_set_fr(5, position_x);
    sh4_set_fr(6, position_y);
    sh4_set_fr(7, position_z);
    sh4_set_fr(8, record_a);
    sh4_set_fr(9, record_b);
    sh4_set_fr(10, tex_u);
    sh4_set_fr(11, tex_v);
    /* the stores run with FPSCR.SZ set, as in the original */
    sh4_fschg();
    *(f32 *)(out + 0x34) = position_x;
    *(f32 *)(out + 0x38) = position_y;
    *(f32 *)(out + 0x3c) = position_z;
    *(f32 *)(out + 0x30) = leftover;
    *(f32 *)(out + 0x24) = colour_r;
    *(f32 *)(out + 0x28) = colour_g;
    *(f32 *)(out + 0x2c) = colour_b;
    *(f32 *)(out + 0x20) = alpha;
    *(f32 *)(out + 0x14) = tex_v;
    *(f32 *)(out + 0x10) = tex_u;
    *(f32 *)(out + 0x0c) = record_b;
    *(f32 *)(out + 0x08) = record_a;
    sh4_fschg();
    *(u32 *)(out + 0x04) = record_word;
    *(u32 *)(out + 0x00) = PVR_PCW_VERTEX;
    sh4_set_r(14, base + 0x40u);
}
