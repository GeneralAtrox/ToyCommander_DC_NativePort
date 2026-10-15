#include "tc_rt.h"

s32 fn_8c033600(s32 param_1, u32 param_2)
{
    u32 base = (u32)param_1;
    u32 uVar6;
    u32 iVar11;
    u32 iVar12;
    u32 rowsz;
    u32 product;
    u32 iVar4;
    u32 iVar9;
    u32 iVar10;
    u32 local_20;
    u32 q;
    u32 stride;
    u32 step;
    u32 dst;
    u32 dst_end;
    u32 src;
    u32 b;
    u32 w;
    u32 g;
    s32 z;
    TcArgs a = { { 0, 0, 0, 0 }, { 0 } };

    if (rd8(base + 2) != 0x42 || rd8(base + 3) != 0x4d) {
        return 0;
    }
    iVar12 = base + 2 + rd32(base + 0x0c);
    uVar6 = rd32(base + 0x14);
    iVar11 = rd32(base + 0x18);
    if ((s16)rd16(base + 0x1e) != 4) {
        return 0;
    }
    if (rd32(base + 0x20) != 0) {
        return 0;
    }

    /* Unpack 16 words of 4bpp source into 4444 pixels at param_2. */
    dst_end = param_2 + 0x20;
    src = base + 0x38;
    dst = param_2;
    while (dst < dst_end) {
        for (g = 0; g < 4; g++) {
            /* One group: 4 source bytes -> 1 word (asm 8c0336fa / 8c03373c / 8c03377e / 8c0337c0). */
            wr16(dst, 0);

            b = rd8(src);
            src += 1;
            w = rd16(dst);
            w |= (b >> 4) & 0xf;
            wr16(dst, (u16)w);

            b = rd8(src);
            src += 1;
            w = rd16(dst);
            w |= ((b >> 4) & 0xf) << 4;
            wr16(dst, (u16)w);

            b = rd8(src);
            src += 1;
            w = rd16(dst);
            w |= ((b >> 4) & 0xf) << 8;
            wr16(dst, (u16)w);

            w = rd16(dst);
            w |= 0xf000;
            wr16(dst, (u16)w);

            src += 1;
            dst += 2;
        }
    }

    if ((s32)iVar11 >= 0) {
        a.r[0] = iVar11;
        iVar10 = tc_call(0x8c067f80u, &a) - 1;
        iVar9 = 0xffffffffu;
        local_20 = 0xffffffffu;
    } else {
        iVar10 = 0;
        iVar9 = iVar11;
        local_20 = 1;
    }

    rowsz = (u32)((s32)(uVar6 + (u32)((s32)uVar6 < 0)) >> 1);

    product = iVar11 * rowsz;
    a.r[0] = product;
    iVar4 = tc_call(0x8c04f0cc, &a);
    if (iVar4 == 0) {
        return 0;
    }

    a.r[0] = iVar4;
    a.r[1] = product;
    (void)tc_call(0x8c04eed8, &a);

    /* Padded row stride: round the row size up to a multiple of 4 (C-style remainder). */
    if ((uVar6 & 1) == 0) {
        z = (s32)rowsz >= 0 ? (s32)(rowsz & 3u) : -(s32)(((u32)0 - rowsz) & 3u);
        stride = (z == 0) ? rowsz : rowsz - (u32)z + 4;
    } else {
        q = (u32)((s32)((uVar6 + 1) + (u32)((s32)(uVar6 + 1) < 0)) >> 1);
        z = (s32)q >= 0 ? (s32)(q & 3u) : -(s32)(((u32)0 - q) & 3u);
        stride = (z == 0) ? q : q - (u32)z + 4;
    }

    dst = iVar4;
    src = iVar12 + iVar10 * stride;
    step = stride * local_20;
    while (iVar10 != iVar9) {
        a.r[0] = dst;
        a.r[1] = src;
        a.r[2] = stride;
        (void)tc_call(0x8c04efa8u, &a);
        dst += rowsz;
        iVar10 += local_20;
        src += step;
    }

    return (s32)iVar4;
}
