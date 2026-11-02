#include "game.h"

/* Writes two TA vertices at r14 and advances r14 by two vertices. The first vertex takes the
   source's word and two floats followed by mat->row[2].x/y; the second takes g_vtxAlpha, row 1,
   the untouched fr4, then row 0. The loaded values are left in fr0..fr11. */
void Lib_VtxEmitPair(s32 vtxSrcAddr, u32 mat3Addr)
{
    const Mat3 *mat = (const Mat3 *)(uintptr_t)mat3Addr;
    const u8 *src = (const u8 *)(uintptr_t)(u32)vtxSrcAddr;
    u32 base = sh4_r(14);
    u32 *out = (u32 *)(uintptr_t)base;
    f32 *outf = (f32 *)(uintptr_t)base;
    f32 alpha = g_vtxAlpha;
    f32 m00 = mat->row[0].x;
    f32 m01 = mat->row[0].y;
    f32 m02 = mat->row[0].z;
    f32 m10 = mat->row[1].x;
    f32 m11 = mat->row[1].y;
    f32 m12 = mat->row[1].z;
    f32 m20 = mat->row[2].x;
    f32 m21 = mat->row[2].y;
    u32 word = *(const u32 *)(src + 4);
    f32 a = *(const f32 *)(src + 8);
    f32 b = *(const f32 *)(src + 12);
    /* fr4 is never loaded: it is emitted with its entry value */
    f32 keep = sh4_fr(4);

    sh4_set_fr(0, alpha);
    sh4_set_fr(1, m10);
    sh4_set_fr(2, m11);
    sh4_set_fr(3, m12);
    sh4_set_fr(5, m00);
    sh4_set_fr(6, m01);
    sh4_set_fr(7, m02);
    sh4_set_fr(8, a);
    sh4_set_fr(9, b);
    sh4_set_fr(10, m20);
    sh4_set_fr(11, m21);

    /* pair moves */
    sh4_fschg();
    outf[14] = m01;
    outf[15] = m02;
    outf[12] = keep;
    outf[13] = m00;
    outf[10] = m11;
    outf[11] = m12;
    outf[8] = alpha;
    outf[9] = m10;
    outf[4] = m20;
    outf[5] = m21;
    outf[2] = a;
    outf[3] = b;
    sh4_fschg();

    out[1] = word;
    out[0] = PVR_PCW_VERTEX;

    /* In the store-queue window the unwritten words 6 and 7 still hold the queue's old contents
       (the block sent two vertices earlier). */
    if ((base & 0xfc000000u) == 0xe0000000u) {
        out[6] = *(u32 *)(uintptr_t)(base - 0x28u);
        out[7] = *(u32 *)(uintptr_t)(base - 0x24u);
    }

    sh4_set_r(14, base + 2 * PVR_VERTEX_SIZE);
}
