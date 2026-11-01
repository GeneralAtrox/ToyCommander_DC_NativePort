#include "game.h"

/* Writes two TA vertices at the TA write pointer (r14) and advances r14 by 0x40. The first vertex starts with
 * PVR_PCW_VERTEX; its words 0x18 and 0x1c are never stored, so in the store-queue window they keep the old
 * contents of the slot (copied from the previous block). The FPU registers keep the values written here. */
void Lib_VtxEmitPair(s32 vtxSrcAddr, u32 mat3Addr)
{
    const Mat3 *mat = (const Mat3 *)(uintptr_t)mat3Addr;
    const u8 *src = (const u8 *)(uintptr_t)(u32)vtxSrcAddr;
    Vec3 row0;
    Vec3 row1;
    f32 row2_x;
    f32 row2_y;
    f32 alpha;
    f32 kept_fr4;
    f32 src_8;
    f32 src_12;
    u32 packed_word;
    u32 base;
    u8 *ta;

    base = sh4_r(14);
    ta = (u8 *)(uintptr_t)base;

    alpha = g_vtxAlpha;
    row0 = mat->row[0];
    row1 = mat->row[1];
    row2_x = mat->row[2].x;
    row2_y = mat->row[2].y;
    packed_word = *(const u32 *)(src + 0x04);
    src_8 = *(const f32 *)(src + 0x08);
    src_12 = *(const f32 *)(src + 0x0c);
    kept_fr4 = sh4_fr(4);

    sh4_set_fr(0, alpha);
    sh4_set_fr(1, row1.x);
    sh4_set_fr(2, row1.y);
    sh4_set_fr(3, row1.z);
    sh4_set_fr(5, row0.x);
    sh4_set_fr(6, row0.y);
    sh4_set_fr(7, row0.z);
    sh4_set_fr(8, src_8);
    sh4_set_fr(9, src_12);
    sh4_set_fr(10, row2_x);
    sh4_set_fr(11, row2_y);

    /* Stored from the end backwards, as the original does (pair moves with SZ=1). */
    sh4_fschg();
    *(f32 *)(ta + 0x38) = row0.y;
    *(f32 *)(ta + 0x3c) = row0.z;
    *(f32 *)(ta + 0x30) = kept_fr4;
    *(f32 *)(ta + 0x34) = row0.x;
    *(f32 *)(ta + 0x28) = row1.y;
    *(f32 *)(ta + 0x2c) = row1.z;
    *(f32 *)(ta + 0x20) = alpha;
    *(f32 *)(ta + 0x24) = row1.x;
    *(f32 *)(ta + 0x10) = row2_x;
    *(f32 *)(ta + 0x14) = row2_y;
    *(f32 *)(ta + 0x08) = src_8;
    *(f32 *)(ta + 0x0c) = src_12;
    sh4_fschg();
    *(u32 *)(ta + 0x04) = packed_word;
    *(u32 *)(ta + 0x00) = PVR_PCW_VERTEX;

    /* Store-queue window: the pref sends the 32-byte line holding r14. The queue repeats every 0x40
     * bytes, so the line's words below r14 hold what was stored 0x40 bytes further on, and the vertex
     * words 0x18/0x1c (never stored) keep the queue's old contents from 0x40 bytes earlier. */
    if ((base & 0xFC000000u) == 0xE0000000u) {
        u32 lead = base & 0x1Fu;
        u8 *line = ta - lead;
        u32 offset;

        *(u32 *)(ta + 0x18) = *(const u32 *)(ta - 0x28);
        *(u32 *)(ta + 0x1c) = *(const u32 *)(ta - 0x24);
        for (offset = 0; offset < lead; offset += 4u) {
            *(u32 *)(line + offset) = *(const u32 *)(line + offset + 0x40u);
        }
    }

    sh4_set_r(14, base + 0x40u);
}
