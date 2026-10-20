#include "tc_rt.h"

/* sign-extend the low byte / halfword of a value (mov.b / mov.w loads) */
static u32 sx8(u32 v)
{
    v &= 0xffu;
    return (v & 0x80u) ? (v | 0xffffff00u) : v;
}

static u32 sx16(u32 v)
{
    v &= 0xffffu;
    return (v & 0x8000u) ? (v | 0xffff0000u) : v;
}

/* shar: arithmetic shift right by one; the T bit is bit 0 of the input */
static u32 shar1(u32 x)
{
    return (x >> 1) | (x & 0x80000000u);
}

void fn_8c09d008(u32 param_1, s32 param_2)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r14;
    u32 t;
    u32 b;
    u32 slot;
    u32 p;
    u32 target;
    TcArgs args = {{0}, {0}, {0}, {0}};

    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    r7 = rd32(param_1 + 4u);
    r5 = rd8(r7 + 2u);
    r0 = sx16(rd16(r7));
    r3 = rd32(param_1 + 8u);
    t = r0 & 1u;
    r0 = shar1(r0);
    r0 = 0u;                       /* delay slot of bf/s */
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

    /* 8c09d01e: loop */
    for (;;) {
        r1 = r0 & 0xffu;
        r0 = sx16(rd16(r7 + 8u));
        r7 += 8u;
        r5 += r1;
        t = r0 & 1u;
        r0 = shar1(r0);
        r2 = rd32(r3 + r0);        /* delay slot of bt/s */
        if (t != 0u) {
            break;
        }
        t = (r2 == r6) ? 1u : 0u;
        r0 = sx8(rd8(r7 + 2u));    /* delay slot of bt/s */
        if (t == 0u) {
            break;
        }
    }

    wr32(param_1 + 4u, r7);
    wr32(param_1 + 0x10u, r2);

    /* 8c09d036: store loop */
    for (;;) {
        r0 = sx8(rd8(r10));
        r10 += 1u;
        /* pref @r14 (8c09d038): a store-queue slot sends its 32 bytes; the bytes at or after
         * r14 in that slot were never stored to in this run, so they hold the block 0x40 earlier. */
        if ((r14 & 0xfc000000u) == 0xe0000000u) {
            slot = r14 & 0xffffffe0u;
            for (p = r14 & 0x1fu; p < 0x20u; p += 4u) {
                wr32(slot + p, rd32(slot - 0x40u + p));
            }
        }
        r2 = rd32(r13);
        t = r0 & 1u;
        r0 = shar1(r0);
        if (t != 0u) {
            /* 8c09cfe0 */
            b = sx8(rd8(r9));
            r9 += 1u;
            r0 = r0 << 2;
            r3 = rd32(param_1);
            r10 = b << 2;
            r1 = rd32(r8 + r0);
            r13 += 8u;
            r10 = r10 << 1;
            r1 += r11;
            r11 = r1;
            r2 += r11;
            r10 += r3;
            wr32(r14, r2);
            r5 -= 1u;
            wr32(r14 + 4u, r2);
            r14 += 8u;
            if (r5 != 0u) {
                continue;
            }
            break;
        } else {
            /* 8c09d040 */
            r0 = r0 << 2;
            r1 = rd32(r8 + r0);
            r13 += 8u;
            r1 += r11;
            r11 = r1;
            r2 += r11;
            r5 -= 1u;
            wr32(r14, r2);
            wr32(r14 + 4u, r2);
            r14 += 8u;
            if (r5 != 0u) {
                continue;
            }
            break;
        }
    }

    /* 8c09d000: tail jump through r4+0x10 with r12 = 0 */
    target = rd32(param_1 + 0x10u);
    r6 = target;
    r12 = 0u;

    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = param_1;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(target, &args);
    return;
}
