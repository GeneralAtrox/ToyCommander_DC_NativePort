#include "tc_rt.h"

static u32 sx8(u32 v)
{
    return (u32)(s32)(s8)(u8)v;
}

static u32 sx16(u32 v)
{
    return (u32)(s32)(s16)(u16)v;
}

static u32 sar1(u32 v)
{
    return (u32)((s32)v >> 1);
}

void fn_8c09d738(u32 param_1, s32 param_2)
{
    TcArgs args;
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = param_1;
    u32 r5 = 0;
    u32 r6 = (u32)param_2;
    u32 r7 = 0;
    u32 r8 = sh4_r(8);
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r11 = sh4_r(11);
    u32 r12 = sh4_r(12);
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    u32 tt = 0;
    u32 i = 0;

    /* 8c09d738 .. 8c09d744 */
    r7 = rd32(r4 + 4u);
    r5 = rd8(r7 + 2u);
    r0 = sx16(rd16(r7));
    r3 = rd32(r4 + 8u);
    tt = r0 & 1u;
    r0 = sar1(r0);
    r0 = 0;
    if (tt != 0u) {
        /* 8c09d748 */
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

    /* 8c09d74e .. 8c09d75e : table walk loop */
    for (;;) {
        r1 = r0 & 0xffu;
        r0 = sx16(rd16(r7 + 8u));
        r7 += 8u;
        r5 += r1;
        tt = r0 & 1u;
        r0 = sar1(r0);
        r2 = rd32(r3 + r0);
        if (tt != 0u) {
            break;
        }
        tt = (r2 == r6) ? 1u : 0u;
        r0 = sx8(rd8(r7 + 2u));
        if (tt == 0u) {
            break;
        }
    }

    /* 8c09d762 */
    wr32(r4 + 4u, r7);
    wr32(r4 + 16u, r2);
    r5 = sar1(r5);

    /* 8c09d768 .. 8c09d816 : bit-stream loop */
    for (;;) {
        /* 8c09d768 */
        r6 = sx8(rd8(r10));
        r0 = sx8(rd8(r10));
        r10 += 1u;
        r6 = sar1(r6);
        tt = ((r0 & 1u) == 0u) ? 1u : 0u;
        r0 = sx8(r6);
        if (tt == 0u) {
            /* 8c09d774 */
            r10 = sx8(rd8(r9));
            r9 += 1u;
            r3 = rd32(r4);
            r10 = (r10 << 3) + r3;
        }

        /* 8c09d77e */
        r6 = sx8(rd8(r10));
        r0 = r0 + 0xffffff80u;
        r0 <<= 2;
        r6 = sar1(r6);
        r3 = rd32(r8 + r0);
        r12 += r3;
        r0 = sx8(rd8(r10));
        r10 += 1u;
        tt = ((r0 & 1u) == 0u) ? 1u : 0u;
        r0 = sx8(r6);
        if (tt == 0u) {
            /* 8c09d792 */
            r10 = sx8(rd8(r9));
            r9 += 1u;
            r3 = rd32(r4);
            r10 = (r10 << 3) + r3;
        }

        /* 8c09d79c */
        r0 = r0 + 0xffffff80u;
        r6 = sx8(rd8(r10));
        r0 <<= 2;
        r3 = rd32(r8 + r0);
        r6 = sar1(r6);
        r0 = sx8(rd8(r10));
        r10 += 1u;
        r3 <<= 16;
        r12 += r3;
        tt = ((r0 & 1u) == 0u) ? 1u : 0u;
        r0 = sx8(r6);
        if (tt == 0u) {
            /* 8c09d7b2 */
            r10 = sx8(rd8(r9));
            r9 += 1u;
            r3 = rd32(r4);
            r10 = (r10 << 3) + r3;
        }

        /* 8c09d7bc */
        r0 <<= 2;
        r7 = rd32(r13);
        r3 = rd32(r8 + r0);
        r2 = 0x00ffffffu;
        r11 += r3;
        r1 = 0xff000000u;
        r7 &= r2;
        r3 = r7;
        r3 <<= 16;
        r3 &= r1;
        r7 += r3;
        r3 = r12;
        r3 += r11;
        r7 += r3;
        wr32(r14, r7);
        wr32(r14 + 4u, r7);

        /* 8c09d7dc */
        r6 = sx8(rd8(r10));
        r0 = sx8(rd8(r10));
        r10 += 1u;
        r6 = sar1(r6);
        tt = ((r0 & 1u) == 0u) ? 1u : 0u;
        r0 = sx8(r6);
        if (tt == 0u) {
            /* 8c09d7e8 */
            r10 = sx8(rd8(r9));
            r9 += 1u;
            r3 = rd32(r4);
            r10 = (r10 << 3) + r3;
        }

        /* 8c09d7f2 */
        r6 = rd32(r13 + 8u);
        r5 -= 1u;
        tt = (r5 == 0u) ? 1u : 0u;
        r2 = 0x0000ff00u;
        r0 <<= 2;
        r1 = 0x00ff00ffu;
        r13 += 16u;
        r3 = rd32(r8 + r0);
        r6 &= r2;
        r11 += r3;
        r3 = r6;
        r3 <<= 16;
        r6 += r3;
        r7 &= r1;
        r6 += r7;
        r6 += r11;
        wr32(r14 + 8u, r6);
        wr32(r14 + 12u, r6);
        r14 += 16u;
        if (tt != 0u) {
            break;
        }
    }

    /* 8c09d818 .. 8c09d81a : tail jump through the pointer stored at +0x10 */
    r6 = rd32(r4 + 16u);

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
    for (i = 0; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0; i < 4u; i++) {
        args.rlo[i] = 0;
    }
    (void)tc_call(r6, &args);
}
