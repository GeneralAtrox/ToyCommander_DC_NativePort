#include "tc_rt.h"

/* Copies one 8-byte block from guest src to guest dst, low word first. */
static void copy_pair(u32 dst, u32 src)
{
    u32 lo = rd32(src);
    u32 hi = rd32(src + 0x4);
    wr32(dst, lo);
    wr32(dst + 0x4, hi);
}

void fn_8c03d3ec(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 r4;
    u32 r12;
    u32 src;
    u32 dst;
    TcArgs args = {0};

    /* mov.l @(0x84,r13),r4 ; mov.l @(0x10c,r4),r12 */
    r4 = rd32(r13 + 0x84);
    r12 = rd32(r4 + 0x10c);

    /* r4 = r4, r5 = r13 + 0x184 (add r13,r5 in the delay slot), r6 = [r12+0x2b4], r7 = [r12+0x2b8] */
    args.r[0] = r4;
    args.r[1] = r13 + 0x184;
    args.r[2] = rd32(r12 + 0x2b4);
    args.r[3] = rd32(r12 + 0x2b8);
    tc_call(0x8c03af80u, &args);

    /* Copy 0x30 bytes from r13+0x184 to r13+0x154, in 8-byte pairs. */
    src = r13 + 0x184;
    dst = r13 + 0x154;
    copy_pair(dst + 0x00, src + 0x00);
    copy_pair(dst + 0x08, src + 0x08);
    copy_pair(dst + 0x10, src + 0x10);
    copy_pair(dst + 0x18, src + 0x18);
    copy_pair(dst + 0x20, src + 0x20);
    copy_pair(dst + 0x28, src + 0x28);
}
