#include "tc_rt.h"

/* mov.b @rN,rM : sign-extended byte load */
static u32 ld_s8(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

/* mov.w @rN,rM : sign-extended word load */
static u32 ld_s16(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

/* pref @a on a store-queue slot: the 32-byte block sent is the one stored 0x40 bytes earlier */
static void sq_pref_copy(u32 a)
{
    u32 blk = a & 0xffffffe0u;
    u32 j;
    if ((a & 0xfc000000u) != 0xe0000000u)
        return;
    for (j = a & 0x1fu; j < 32u; j += 4u)
        wr32(blk + j, rd32(blk - 0x40u + j));
}

void fn_8c09d55c(u32 param_1, s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = param_1, r5 = 0, r6 = (u32)param_2, r7 = 0;
    u32 r8 = sh4_r(8), r9 = sh4_r(9), r10 = sh4_r(10), r11 = sh4_r(11);
    u32 r12 = sh4_r(12), r13 = sh4_r(13), r14 = sh4_r(14), t = 0;
    TcArgs args = {{0u, 0u, 0u, 0u},
                   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                   {0u, 0u, 0u, 0u}};

    /* 8c09d55c .. 8c09d56a */
    r7 = rd32(r4 + 4);
    r5 = rd8(r7 + 2);
    r0 = ld_s16(r7);
    r3 = rd32(r4 + 8);
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    r0 = 0;
    if (t == 0) goto L572;

    /* 8c09d56c .. 8c09d570 */
    r2 = rd32(r7 + 4);
    r13 = r14 + r2;

L572:
    /* 8c09d572 .. 8c09d57e */
    r1 = r0 & 0xffu;
    r0 = ld_s16(r7 + 8);
    r7 += 8;
    r5 += r1;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0) goto L586;

    /* 8c09d580 .. 8c09d584 */
    t = (r2 == r6) ? 1u : 0u;
    r0 = ld_s8(r7 + 2);
    if (t != 0) goto L572;

L586:
    /* 8c09d586 .. 8c09d58a */
    wr32(r4 + 4, r7);
    wr32(r4 + 0x10, r2);
    r7 = 0x00ffffffu;

L58c:
    /* 8c09d58c .. 8c09d596 */
    sq_pref_copy(r14);
    r0 = ld_s8(r10);
    r10 += 1;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    r0 += 0xffffff80u;
    if (t == 0) goto L5a2;

    /* 8c09d598 .. 8c09d5a0 */
    r10 = ld_s8(r9);
    r9 += 1;
    r3 = rd32(r4);
    r10 <<= 2;
    r10 <<= 1;
    r10 += r3;

L5a2:
    /* 8c09d5a2 .. 8c09d5ac */
    r0 <<= 2;
    r3 = rd32(r8 + r0);
    r12 += r3;
    r0 = ld_s8(r10);
    r10 += 1;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    if (t == 0) goto L5ba;

    /* 8c09d5b0 .. 8c09d5b8 */
    r10 = ld_s8(r9);
    r9 += 1;
    r10 <<= 2;
    r3 = rd32(r4);
    r10 <<= 1;
    r10 += r3;

L5ba:
    /* 8c09d5ba .. 8c09d5c8 */
    r0 += 0xffffff80u;
    r0 <<= 2;
    r3 = rd32(r8 + r0);
    r0 = ld_s8(r10);
    r10 += 1;
    r3 <<= 16;
    r12 += r3;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    if (t == 0) goto L5d6;

    /* 8c09d5cc .. 8c09d5d4 */
    r10 = ld_s8(r9);
    r9 += 1;
    r10 <<= 2;
    r3 = rd32(r4);
    r10 <<= 1;
    r10 += r3;

L5d6:
    /* 8c09d5d6 .. 8c09d5f6 */
    r6 = rd32(r13);
    r13 += 4;
    r0 <<= 2;
    r6 &= r7;
    r3 = rd32(r8 + r0);
    r2 = 0xff000000u;
    r11 += r3;
    r3 = r6;
    r0 = ld_s8(r10);
    r10 += 1;
    r1 = r12;
    r3 <<= 16;
    r1 += r11;
    r3 &= r2;
    r6 += r3;
    r1 += r6;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    wr32(r14, r1);
    if (t == 0) goto L602;

    /* 8c09d5f8 .. 8c09d600 */
    r10 = ld_s8(r9);
    r9 += 1;
    r3 = rd32(r4);
    r10 <<= 2;
    r10 <<= 1;
    r10 += r3;

L602:
    /* 8c09d602 .. 8c09d60e */
    r0 += 0xffffff80u;
    r0 <<= 2;
    r3 = rd32(r8 + r0);
    r12 += r3;
    r0 = ld_s8(r10);
    r10 += 1;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    if (t == 0) goto L61c;

    /* 8c09d612 .. 8c09d61a */
    r10 = ld_s8(r9);
    r9 += 1;
    r10 <<= 2;
    r3 = rd32(r4);
    r10 <<= 1;
    r10 += r3;

L61c:
    /* 8c09d61c .. 8c09d62a */
    r0 += 0xffffff80u;
    r0 <<= 2;
    r3 = rd32(r8 + r0);
    r0 = ld_s8(r10);
    r10 += 1;
    r3 <<= 16;
    r12 += r3;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    if (t == 0) goto L638;

    /* 8c09d62e .. 8c09d636 */
    r10 = ld_s8(r9);
    r9 += 1;
    r10 <<= 2;
    r3 = rd32(r4);
    r10 <<= 1;
    r10 += r3;

L638:
    /* 8c09d638 .. 8c09d656 */
    r0 <<= 2;
    r6 = rd32(r13);
    r13 += 4;
    r5 -= 1;
    t = (r5 == 0) ? 1u : 0u;
    r2 = 0xff000000u;
    r6 &= r7;
    r3 = rd32(r8 + r0);
    r11 += r3;
    r3 = r6;
    r3 <<= 16;
    r3 &= r2;
    r6 += r3;
    r3 = r12;
    r3 += r11;
    r3 += r6;
    wr32(r14 + 4, r3);
    r14 += 8;
    if (t == 0) goto L58c;

    /* 8c09d65a .. 8c09d65e : tail jump through @(0x10,r4) */
    r6 = rd32(r4 + 0x10);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = rd32(0x8cffe000u + 0u);
    args.s[1] = rd32(0x8cffe000u + 4u);
    args.s[2] = rd32(0x8cffe000u + 8u);
    args.s[3] = rd32(0x8cffe000u + 12u);
    args.s[4] = rd32(0x8cffe000u + 16u);
    args.s[5] = rd32(0x8cffe000u + 20u);
    args.s[6] = rd32(0x8cffe000u + 24u);
    args.s[7] = rd32(0x8cffe000u + 28u);
    (void)tc_call(r6, &args);
    return;
}
