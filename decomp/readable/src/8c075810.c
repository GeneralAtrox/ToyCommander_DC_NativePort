#include "game.h"

/* Emits one textured strip point as two TA vertices (0x40 bytes) at the TA write pointer r14, then advances r14.
   The second vertex's words 6 and 7 (its colour words) are never stored: they keep the store queue's old contents,
   which in the store-queue window is the block sent before this one. */
void Lib_VtxEmitTexF(const LibClipPos *pos, const LibClipTexAttr *attr, f32 offsetAlpha)
{
    /* Every input is read before the block is written: the block may overlap the input structs. */
    f32 posX = pos->x;
    f32 posY = pos->y;
    f32 posInvW = pos->inv_w;
    f32 uv0 = attr->uv[0];
    f32 uv1 = attr->uv[1];
    f32 alpha = attr->alpha;
    f32 baseRgb0 = attr->base_rgb[0];
    f32 baseRgb1 = attr->base_rgb[1];
    f32 baseRgb2 = attr->base_rgb[2];
    f32 offsetRgb0 = attr->offset_rgb[0];
    f32 offsetRgb1 = attr->offset_rgb[1];
    f32 offsetRgb2 = attr->offset_rgb[2];

    u32 blockAddr = sh4_r(14);
    u32 *words = (u32 *)(uintptr_t)blockAddr;
    f32 *floats = (f32 *)(uintptr_t)blockAddr;

    sh4_set_r(14, blockAddr + 2u * PVR_VERTEX_SIZE);

    /* Stored from the end down, as pairs: with an unaligned r14 the words alias in the store queue,
       so the order decides which value wins. */
    floats[14] = offsetRgb1;
    floats[15] = offsetRgb2;
    floats[12] = offsetAlpha;
    floats[13] = offsetRgb0;
    floats[10] = baseRgb1;
    floats[11] = baseRgb2;
    floats[8] = alpha;
    floats[9] = baseRgb0;
    floats[4] = uv0;
    floats[5] = uv1;
    floats[2] = posY;
    floats[3] = posInvW;
    floats[1] = posX;
    words[0] = PVR_PCW_VERTEX;

    if (blockAddr >= 0xe0000000u && blockAddr < 0xe4000000u) {
        u32 *previousWords = (u32 *)(uintptr_t)(blockAddr - 0x40u);

        u32 lineAddr = blockAddr & ~0x1fu;
        u32 addr;

        words[6] = previousWords[6];
        words[7] = previousWords[7];

        /* With r14 inside its line, the block's tail lands in the same store queue as the head's line,
           and the final pref sends it there, below r14. */
        for (addr = lineAddr; addr < blockAddr; addr += 4u) {
            *(u32 *)(uintptr_t)addr = *(u32 *)(uintptr_t)(addr + 0x40u);
        }
    }

    sh4_set_fr(0, alpha);
    sh4_set_fr(1, baseRgb0);
    sh4_set_fr(2, baseRgb1);
    sh4_set_fr(3, baseRgb2);
    sh4_set_fr(5, offsetRgb0);
    sh4_set_fr(6, offsetRgb1);
    sh4_set_fr(7, offsetRgb2);
    sh4_set_fr(8, posY);
    sh4_set_fr(9, posInvW);
    sh4_set_fr(10, uv0);
    sh4_set_fr(11, uv1);
}
