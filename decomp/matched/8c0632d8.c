#include "tc_rt.h"

void fn_8c0632d8(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_r5)
{
    TcArgs args = {0};
    u32 dst = param_2;
    u32 t0;
    u32 t1;

    /* 8c0632d8: mov.l r13,@-r15 */
    wr32(0x8cffdffc, dst);

    /* 8c0632de..8c063302: copy 0x24 bytes from param_3 to dst */
    t0 = rd32(param_3 + 0x0);
    t1 = rd32(param_3 + 0x4);
    wr32(dst + 0x0, t0);
    wr32(dst + 0x4, t1);
    t0 = rd32(param_3 + 0x8);
    t1 = rd32(param_3 + 0xc);
    wr32(dst + 0x8, t0);
    wr32(dst + 0xc, t1);
    t0 = rd32(param_3 + 0x10);
    t1 = rd32(param_3 + 0x14);
    wr32(dst + 0x10, t0);
    wr32(dst + 0x14, t1);
    t0 = rd32(param_3 + 0x18);
    t1 = rd32(param_3 + 0x1c);
    wr32(dst + 0x18, t0);
    wr32(dst + 0x1c, t1);
    t0 = rd32(param_3 + 0x20);
    wr32(dst + 0x20, t0);

    /* 8c063308: fmov fr4,@(0x84,r13), fr4 holds param_1 (32-bit store) */
    wr32(dst + 0x84, param_1);

    /* 8c06330a..8c063314: param_4[0..2] -> dst+0x48..0x50 */
    t0 = rd32(param_4 + 0x0);
    t1 = rd32(param_4 + 0x4);
    wr32(dst + 0x48, t0);
    wr32(dst + 0x4c, t1);
    t0 = rd32(param_4 + 0x8);
    wr32(dst + 0x50, t0);

    /* 8c063316..8c063328: param_5 (stack) -> dst+0x54..0x5c */
    t0 = rd32(param_5 + 0x0);
    t1 = rd32(param_5 + 0x4);
    wr32(dst + 0x54, t0);
    wr32(dst + 0x58, t1);
    t0 = rd32(param_5 + 0x8);
    wr32(dst + 0x5c, t0);

    /* 8c06332a..8c063338: param_6 (stack) -> dst+0x60..0x68 */
    t0 = rd32(param_6 + 0x0);
    t1 = rd32(param_6 + 0x4);
    wr32(dst + 0x60, t0);
    wr32(dst + 0x64, t1);
    t0 = rd32(param_6 + 0x8);
    wr32(dst + 0x68, t0);

    /* 8c06333e..8c063348: param_7 (stack) -> dst+0x6c..0x74 */
    t0 = rd32(param_7 + 0x0);
    t1 = rd32(param_7 + 0x4);
    wr32(dst + 0x6c, t0);
    wr32(dst + 0x70, t1);
    t0 = rd32(param_7 + 0x8);
    wr32(dst + 0x74, t0);

    /* 8c06334c: bsr 0x8c063368, r4 = dst, r5 = param_r5 (r6, r7 unchanged) */
    args.r[0] = dst;
    args.r[1] = param_r5;
    args.r[2] = param_3;
    args.r[3] = param_4;
    (void)tc_call(0x8c063368, &args);

    /* 8c063350..8c063360: stack params 8, 9, 10 -> dst+0x88, 0x8c, 0x90 */
    wr32(dst + 0x88, param_8);
    wr32(dst + 0x8c, param_9);
    wr32(dst + 0x90, param_10);
}
