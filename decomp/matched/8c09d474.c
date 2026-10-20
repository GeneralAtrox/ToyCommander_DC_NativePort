#include "tc_rt.h"

static u32 ld8s(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

static u32 ld16s(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

static u32 sar1(u32 v)
{
    return (u32)(((s32)v) >> 1);
}

void fn_8c09d474(u32 param_1, s32 param_2)
{
    TcArgs a;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u, r14 = 0u;
    u32 t = 0u;
    u32 target = 0u;
    u32 i = 0u;

    r4 = param_1;
    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    /* prologue */
    r7 = rd32(r4 + 4u);
    r5 = (u32)rd8(r7 + 2u);
    r0 = ld16s(r7);
    r3 = rd32(r4 + 8u);
    t = r0 & 1u;
    r0 = sar1(r0);
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }
    r0 = 0u;

    /* search loop: do { ... } while (r2 == r6) */
    for (;;) {
        r1 = r0 & 0xffu;
        r0 = ld16s(r7 + 8u);
        r7 = r7 + 8u;
        r5 = r5 + r1;
        t = r0 & 1u;
        r0 = sar1(r0);
        r2 = rd32(r3 + r0);
        if (t != 0u) {
            break;
        }
        if (r2 != r6) {
            break;
        }
        r0 = ld8s(r7 + 2u);
    }

    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    r7 = 0xff00ff00u;

    /* main loop */
    do {
        /* pref @r14: sends the 32-byte store-queue slot; at a block start
           the slot was never stored to, so it holds the block from 0x40 earlier */
        if ((r14 & 0xfc000000u) == 0xe0000000u && (r14 & 0x1fu) == 0u) {
            for (i = 0u; i < 8u; i++) {
                wr32(r14 + 4u * i, rd32(r14 - 0x40u + 4u * i));
            }
        }

        /* step 1 */
        r0 = ld8s(r10);
        r10 = r10 + 1u;
        t = r0 & 1u;
        r0 = sar1(r0) - 0x80u;
        if (t != 0u) {
            r10 = ld8s(r9);
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r10 = r10 + rd32(r4);
        }
        r0 = r0 << 2;
        r3 = rd32(r8 + r0);
        r0 = ld8s(r10);
        r10 = r10 + 1u;
        r12 = r12 + r3;
        t = r0 & 1u;
        r0 = sar1(r0) - 0x80u;
        if (t != 0u) {
            r10 = ld8s(r9);
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r10 = r10 + rd32(r4);
        }

        /* step 2 */
        r0 = r0 << 2;
        r3 = rd32(r8 + r0);
        r3 = r3 << 16;
        r0 = ld8s(r10);
        r10 = r10 + 1u;
        r12 = r12 + r3;
        t = r0 & 1u;
        r0 = sar1(r0);
        if (t != 0u) {
            r10 = ld8s(r9);
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r10 = r10 + rd32(r4);
        }

        /* step 3 */
        r0 = r0 << 2;
        r6 = rd32(r13);
        r13 = r13 + 4u;
        r3 = rd32(r8 + r0);
        r11 = r11 + r3;
        r0 = ld8s(r10);
        r10 = r10 + 1u;
        t = r0 & 1u;
        r0 = sar1(r0);
        r6 = r6 + r11;
        if (t != 0u) {
            r10 = ld8s(r9);
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r10 = r10 + rd32(r4);
        }

        /* step 4: store first word, blend with mask r7 */
        r0 = r0 << 2;
        r3 = rd32(r8 + r0);
        r11 = r11 + r3;
        r3 = r3 << 16;
        r3 = r3 + r12;
        r6 = r6 + r3;
        wr32(r14, r6);
        r3 = ~r7;
        r2 = rd32(r13);
        r13 = r13 + 4u;
        r2 = r2 & r7;
        r6 = r6 & r3;
        r6 = r6 + r2;
        r0 = ld8s(r10);
        r10 = r10 + 1u;
        t = r0 & 1u;
        r0 = sar1(r0);
        if (t != 0u) {
            r10 = ld8s(r9);
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r10 = r10 + rd32(r4);
        }

        /* step 5 */
        r0 = r0 << 2;
        r3 = rd32(r8 + r0);
        r11 = r11 + r3;
        r0 = ld8s(r10);
        r10 = r10 + 1u;
        r6 = r6 + r11;
        t = r0 & 1u;
        r0 = sar1(r0);
        r0 = r0 << 2;
        if (t != 0u) {
            r10 = ld8s(r9);
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r10 = r10 + rd32(r4);
        }

        /* step 6: second word */
        r3 = rd32(r8 + r0);
        r5 = r5 - 1u;
        t = (r5 == 0u) ? 1u : 0u;
        r11 = r11 + r3;
        r3 = r3 << 16;
        r3 = r3 + r6;
        wr32(r14 + 4u, r3);
        r14 = r14 + 8u;
    } while (t == 0u);

    /* tail jump through [param_1 + 0x10] */
    target = rd32(r4 + 0x10u);

    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = target;
    a.r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }

    (void)tc_call(target, &a);
    return;
}
