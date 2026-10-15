#include "tc_rt.h"

/* Calls 8c0612cc (returns fr0). Only r4/r5 are argument registers of this callee. */
static f32 callf(u32 target, u32 a4, u32 a5)
{
    TcArgs t = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    t.r[0] = a4;
    t.r[1] = a5;
    return tc_callf(target, &t);
}

/* Calls 8c0612f4 / 8c062310 (r0 ignored). */
static void callv(u32 target, u32 a4, u32 a5)
{
    TcArgs t = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    t.r[0] = a4;
    t.r[1] = a5;
    (void)tc_call(target, &t);
}

/* mov.l x3 copy: 12 bytes from s to d, original access order. */
static void cp12(u32 d, u32 s)
{
    u32 a = rd32(s);
    u32 b = rd32(s + 4u);
    wr32(d, a);
    wr32(d + 4u, b);
    u32 c = rd32(s + 8u);
    wr32(d + 8u, c);
}

/* Record store: fmov v -> @(0x18,p); 12 bytes [sp+0x6c] -> p+0xc; 12 bytes [sp+0x78] -> p. */
static void rec(u32 p, f32 v, u32 sp)
{
    u32 a = sp + 0x6cu;
    u32 b = sp + 0x78u;
    u32 x0, x1, x2, y0, y1, y2;
    wrf32(p + 0x18u, v);
    x0 = rd32(a);
    x1 = rd32(a + 4u);
    wr32(p + 0xcu, x0);
    wr32(p + 0x10u, x1);
    x2 = rd32(a + 8u);
    wr32(p + 0x14u, x2);
    y0 = rd32(b);
    y1 = rd32(b + 4u);
    wr32(p, y0);
    wr32(p + 4u, y1);
    y2 = rd32(b + 8u);
    wr32(p + 8u, y2);
}

/* One compare-and-swap sub-block of the search loops. */
static void sub_block(u32 sp, u32 a4, u32 q, u32 p, u32 off)
{
    f32 c1, c2, d, f3;
    c1 = callf(0x8c0612ccu, a4, sp + 0x6cu);
    wrf32(sp - 4u, c1);
    c2 = callf(0x8c0612ccu, q, sp + 0x6cu);
    d = rdf32(sp - 4u);
    d = d - c2;
    f3 = rdf32(sp + off);
    if (f3 > d) {
        wrf32(sp + off, d);
        cp12(sp + 0x78u, p);
    }
}

void fn_8c07f9ac(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    u32 sp = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    f32 fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;

    /* prologue: push r13..r8, PR; sp -= 180 */
    sp = 0x8cffe000u;
    wr32(sp - 4u, sh4_r(13));
    wr32(sp - 8u, sh4_r(12));
    wr32(sp - 12u, sh4_r(11));
    wr32(sp - 16u, sh4_r(10));
    wr32(sp - 20u, sh4_r(9));
    wr32(sp - 24u, sh4_r(8));
    wr32(sp - 28u, 0u);
    sp = sp - 208u;

    r10 = param_r7;
    wr32(sp, param_r4);
    r4 = r10;
    r7 = sp + 0x84u;
    wr32(sp + 0x10u, param_r5);
    wr32(sp + 4u, param_r6);
    wrf32(sp + 0x28u, param_fr4);
    wrf32(sp + 0x2cu, param_fr5);
    r6 = rd32(sp + 4u);
    r5 = r7 + 8u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr9 = fr9 - fr7;
    fr5 = rdf32(r4);
    r4 = sp;
    fr4 = rdf32(r6);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    callv(0x8c0612f4u, sp + 0x6cu, sp + 0x84u);

    callv(0x8c062310u, sp + 0x90u, sp + 0x84u);

    r9 = 0x8c0a0ee4u;
    fr3 = rdf32(r9);
    wrf32(sp + 8u, fr3);
    r4 = rd32(sp + 0x10u);
    r11 = r4 + 0x60u;
    r13 = r4;
    r12 = r4;
    if (!(r13 >= r11)) {
        do {
            sub_block(sp, rd32(sp + 4u), r13, r12, 8u);
            r12 += 12u;
            r13 += 12u;
            sub_block(sp, rd32(sp + 4u), r13, r12, 8u);
            r12 += 12u;
            r13 += 12u;
            sub_block(sp, rd32(sp + 4u), r13, r12, 8u);
            r12 += 12u;
            r13 += 12u;
            sub_block(sp, rd32(sp + 4u), r13, r12, 8u);
            r12 += 12u;
            r13 += 12u;
        } while (r13 < r11);
    }

    /* LAB_8c07fb0c */
    fr3 = 0.0f;
    fr2 = rdf32(sp + 8u);
    if (!(fr2 > fr3)) {
        r2 = rd32(sp);
        fr1 = rdf32(r2 + 0x18u);
        if (fr2 > fr1) {
            rec(rd32(sp), rdf32(sp + 8u), sp);
        }
    }

    /* LAB_8c07fb66 */
    r4 = sp + 0x6cu;
    fr7 = rdf32(r4);
    r4 += 4u;
    r6 = sp + 0x6cu;
    fr5 = rdf32(r4);
    r4 += 4u;
    r5 = r6 + 8u;
    fr7 = -fr7;
    fr6 = rdf32(r4);
    fr5 = -fr5;
    fr4 = fr6;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr7);
    fr3 = rdf32(r9);
    wrf32(sp + 0xcu, fr3);
    r4 = rd32(sp + 0x10u);
    r13 = r4;
    r12 = r4;
    if (!(r13 >= r11)) {
        do {
            sub_block(sp, r10, r13, r12, 0xcu);
            r12 += 12u;
            r13 += 12u;
            sub_block(sp, r10, r13, r12, 0xcu);
            r12 += 12u;
            r13 += 12u;
            sub_block(sp, r10, r13, r12, 0xcu);
            r12 += 12u;
            r13 += 12u;
            sub_block(sp, r10, r13, r12, 0xcu);
            r12 += 12u;
            r13 += 12u;
        } while (r13 < r11);
    }

    /* LAB_8c07fc82 */
    fr3 = 0.0f;
    fr2 = rdf32(sp + 0xcu);
    if (!(fr2 > fr3)) {
        r2 = rd32(sp);
        fr1 = rdf32(r2 + 0x18u);
        if (fr2 > fr1) {
            rec(rd32(sp), rdf32(sp + 0xcu), sp);
        }
    }
    /* LAB_8c07fcc0 */
    wr32(sp + 0x1cu, 0x8000u);

    /* outer loop: LAB_8c08007a */
    while (rd32(sp + 0x1cu) != 0u) {
        /* LAB_8c07fcd0 */
        r4 = sp + 0x9cu;
        r1 = rd32(sp + 0x1cu);
        r12 = sp + 0x30u;
        r3 = sp;
        sh4_fsca(r1, &fr0, &fr1);
        r5 = r12 + 8u;
        r2 = sp + 0x24u;
        r3 = sp + 0x20u;
        r13 = sp + 0x60u;
        wrf32(r3, fr0);
        wrf32(r2, fr1);
        fr5 = rdf32(r4);
        r4 += 4u;
        fr7 = rdf32(sp + 0x20u);
        fr6 = rdf32(r4);
        r4 += 4u;
        fr5 = fr5 * fr7;
        fr4 = rdf32(r4);
        fr6 = fr6 * fr7;
        r4 = sp + 0x90u;
        fr4 = fr4 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr6);
        wrf32(r12, fr5);
        fr7 = rdf32(sp + 0x24u);
        fr5 = rdf32(r4);
        r4 += 4u;
        r5 = r13 + 8u;
        r6 = r12;
        fr6 = rdf32(r4);
        r4 += 4u;
        fr5 = fr5 * fr7;
        r7 = sp + 0x60u;
        fr4 = rdf32(r4);
        fr6 = fr6 * fr7;
        r4 = r13;
        fr4 = fr4 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr6);
        r5 = r7;
        wrf32(r13, fr5);
        r5 = r7 + 8u;
        fr6 = rdf32(r6);
        r6 += 4u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr7 = rdf32(r6);
        r6 += 4u;
        fr8 = rdf32(r4);
        r4 += 4u;
        fr9 = fr9 + fr6;
        fr4 = rdf32(r6);
        fr5 = rdf32(r4);
        fr8 = fr8 + fr7;
        fr5 = fr5 + fr4;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr8);
        wrf32(r7, fr9);

        fr3 = rdf32(sp + 0x28u);
        r4 = sp + 0x60u;
        fr7 = rdf32(sp + 0x2cu);
        r6 = sp + 0x54u;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr7 = fr7 - fr3;
        r5 = r6;
        fr6 = rdf32(r4);
        r4 += 4u;
        r5 = r6 + 8u;
        fr4 = rdf32(r4);
        r4 = sp;
        fr5 = fr5 * fr7;
        r4 = sp + 0x60u;
        fr4 = fr4 * fr7;
        fr6 = fr6 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr6);
        wrf32(r6, fr5);

        r6 = sp + 0x3cu;
        fr7 = rdf32(sp + 0x28u);
        r5 = r6;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr6 = rdf32(r4);
        r4 += 4u;
        r5 = r6 + 8u;
        fr5 = fr5 * fr7;
        fr4 = rdf32(r4);
        fr6 = fr6 * fr7;
        fr4 = fr4 * fr7;
        wrf32(r5, fr4);
        r4 = 0x84u;
        r7 = sp;
        r5 -= 4u;
        wrf32(r5, fr6);
        r7 = sp + 0x48u;
        wrf32(r6, fr5);
        r6 = sp;
        r4 = sp + 0x84u;
        r5 = r7;
        r6 = sp + 0x54u;
        fr8 = rdf32(r4);
        r4 += 4u;
        fr6 = rdf32(r6);
        r6 += 4u;
        r5 = r7 + 8u;
        fr9 = rdf32(r4);
        r4 += 4u;
        r13 = sp;
        fr7 = rdf32(r6);
        r6 += 4u;
        fr8 = fr8 + fr6;
        fr5 = rdf32(r4);
        r13 = sp + 0x30u;
        fr4 = rdf32(r6);
        fr9 = fr9 + fr7;
        r4 = 0x84u + sp;
        r6 = r13;
        fr5 = fr5 + fr4;
        r6 = r13 + 8u;
        r4 = sp + 0x84u;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr9);
        wrf32(r7, fr8);
        r5 = sp + 0x60u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr10 = rdf32(r4);
        r4 += 4u;
        fr7 = rdf32(r5);
        r5 += 4u;
        r7 = sp;
        fr3 = fr10;
        r7 = sp + 0x6cu;
        fr6 = rdf32(r5);
        r5 += 4u;
        fr10 = fr10 * fr7;
        fr5 = rdf32(r4);
        r4 = sp;
        fr4 = rdf32(r5);
        r4 = sp + 0x48u;
        fr2 = fr5;
        fr5 = fr5 * fr7;
        fr3 = fr3 * fr4;
        r5 = r13;
        fr2 = fr2 * fr6;
        fr8 = fr3;
        fr3 = fr9;
        fr9 = fr9 * fr6;
        fr3 = fr3 * fr4;
        fr8 = fr8 - fr2;
        fr4 = fr9;
        fr4 = fr4 - fr10;
        fr5 = fr5 - fr3;
        wrf32(r6, fr4);
        r6 -= 4u;
        wrf32(r6, fr5);
        r6 = r7;
        wrf32(r13, fr8);
        r6 = r7 + 8u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr6 = rdf32(r5);
        r5 += 4u;
        fr10 = rdf32(r4);
        r4 += 4u;
        fr5 = rdf32(r4);
        fr7 = rdf32(r5);
        r5 += 4u;
        r4 = sp;
        fr3 = fr10;
        fr10 = fr10 * fr6;
        fr4 = rdf32(r5);
        r5 = sp + 0x6cu;
        fr2 = fr5;
        fr2 = fr2 * fr7;
        fr3 = fr3 * fr4;
        fr5 = fr5 * fr6;
        fr8 = fr3;
        fr8 = fr8 - fr2;
        fr3 = fr9;
        fr9 = fr9 * fr7;
        fr3 = fr3 * fr4;
        fr4 = fr9;
        fr4 = fr4 - fr10;
        fr5 = fr5 - fr3;
        wrf32(r6, fr4);
        r6 -= 4u;
        wrf32(r6, fr5);
        wrf32(r7, fr8);
        callv(0x8c0612f4u, sp + 0x6cu, sp + 0x6cu);

        r4 = rd32(sp + 4u);
        r6 = sp + 0x3cu;
        r7 = sp + 0x30u;
        fr6 = rdf32(r6);
        r6 += 4u;
        fr8 = rdf32(r4);
        r4 += 4u;
        r5 = r7;
        fr7 = rdf32(r6);
        r6 += 4u;
        r5 = r7 + 8u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr8 = fr8 + fr6;
        fr4 = rdf32(r6);
        fr5 = rdf32(r4);
        fr9 = fr9 + fr7;
        r10 = 0u;
        fr5 = fr5 + fr4;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr9);
        wrf32(r7, fr8);
        fr3 = rdf32(r9);
        wrf32(sp + 0x14u, fr3);
        r13 = 0u;

        /* mini loop 1: LAB_8c07feb2 / LAB_8c07fe78 */
        for (;;) {
            r11 = 8u;
            r2 = rd32(sp + 0x10u);
            r12 = (((r13 << 1) + r13) << 2) + r2;
            if ((s32)r13 >= (s32)r11) {
                break;
            }
            fr0 = callf(0x8c0612ccu, sp + 0x30u, sp + 0x6cu);
            wrf32(sp - 4u, fr0);
            fr0 = callf(0x8c0612ccu, r12, sp + 0x6cu);
            fr4 = rdf32(sp - 4u);
            fr4 = fr4 - fr0;
            fr3 = rdf32(sp + 0x14u);
            if (fr3 > fr4) {
                wrf32(sp + 0x14u, fr4);
                cp12(sp + 0x78u, r12);
            }
            r13 = r13 + 1u;
        }

        /* LAB_8c07fec6 */
        fr3 = 0.0f;
        fr2 = rdf32(sp + 0x14u);
        if (!(fr2 > fr3)) {
            r2 = rd32(sp);
            fr1 = rdf32(r2 + 0x18u);
            if (fr2 > fr1) {
                rec(rd32(sp), rdf32(sp + 0x14u), sp);
            }
        }

        /* LAB_8c07ff04 */
        r4 = 0x84u + sp;
        r6 = sp + 0x54u;
        r7 = sp;
        r4 = sp + 0x84u;
        fr6 = rdf32(r6);
        r6 += 4u;
        fr8 = rdf32(r4);
        r4 += 4u;
        r7 = sp + 0x48u;
        fr7 = rdf32(r6);
        r6 += 4u;
        r5 = r7;
        fr9 = rdf32(r4);
        r4 += 4u;
        r5 = r7 + 8u;
        fr4 = rdf32(r6);
        fr8 = fr8 - fr6;
        fr5 = rdf32(r4);
        fr9 = fr9 - fr7;
        r4 = 0x84u + sp;
        r13 = sp;
        fr5 = fr5 - fr4;
        r13 = sp + 0x30u;
        r4 = sp + 0x84u;
        r6 = r13;
        r6 = r13 + 8u;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr9);
        r5 = sp;
        wrf32(r7, fr8);
        r5 = sp + 0x60u;
        fr10 = rdf32(r4);
        r4 += 4u;
        fr7 = rdf32(r5);
        r5 += 4u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr5 = rdf32(r4);
        fr6 = rdf32(r5);
        r5 += 4u;
        r4 = r13;
        fr3 = fr9;
        fr9 = fr9 * fr7;
        fr4 = rdf32(r5);
        r5 = sp;
        fr2 = fr5;
        fr5 = fr5 * fr7;
        fr3 = fr3 * fr4;
        r5 = sp + 0x48u;
        fr2 = fr2 * fr6;
        r7 = sp;
        r7 = sp + 0x6cu;
        fr8 = fr3;
        fr3 = fr10;
        fr10 = fr10 * fr6;
        fr3 = fr3 * fr4;
        fr8 = fr8 - fr2;
        fr4 = fr10;
        fr4 = fr4 - fr9;
        fr5 = fr5 - fr3;
        wrf32(r6, fr4);
        r6 -= 4u;
        wrf32(r6, fr5);
        r6 = r7;
        wrf32(r13, fr8);
        r6 = r7 + 8u;
        fr7 = rdf32(r5);
        r5 += 4u;
        fr10 = rdf32(r4);
        r4 += 4u;
        fr6 = rdf32(r5);
        r5 += 4u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr4 = rdf32(r5);
        fr5 = rdf32(r4);
        fr3 = fr9;
        fr3 = fr3 * fr4;
        fr9 = fr9 * fr7;
        fr2 = fr5;
        fr5 = fr5 * fr7;
        r5 = sp;
        fr2 = fr2 * fr6;
        r5 = sp + 0x6cu;
        fr8 = fr3;
        r4 = sp;
        fr3 = fr10;
        fr10 = fr10 * fr6;
        fr3 = fr3 * fr4;
        fr8 = fr8 - fr2;
        fr4 = fr10;
        fr4 = fr4 - fr9;
        fr5 = fr5 - fr3;
        wrf32(r6, fr4);
        r6 -= 4u;
        wrf32(r6, fr5);
        wrf32(r7, fr8);
        callv(0x8c0612f4u, sp + 0x6cu, sp + 0x6cu);

        r4 = rd32(sp + 4u);
        r6 = sp + 0x3cu;
        r7 = sp + 0x30u;
        fr8 = rdf32(r4);
        r4 += 4u;
        r6 = sp + 0x3cu;
        fr7 = rdf32(r6);
        r6 += 4u;
        r5 = r7;
        fr9 = rdf32(r4);
        r4 += 4u;
        r5 = r7 + 8u;
        fr6 = rdf32(r6);
        r6 += 4u;
        fr8 = fr8 - fr7;
        fr5 = rdf32(r4);
        fr9 = fr9 - fr6;
        fr4 = rdf32(r6);
        fr5 = fr5 - fr4;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr9);
        wrf32(r7, fr8);
        fr3 = rdf32(r9);
        wrf32(sp + 0x18u, fr3);
        r13 = 0u;

        /* mini loop 3: LAB_8c080030 / LAB_8c07ffe8 */
        for (;;) {
            if ((s32)r13 >= (s32)r11) {
                break;
            }
            fr0 = callf(0x8c0612ccu, sp + 0x30u, sp + 0x6cu);
            r12 = (((r13 << 1) + r13) << 2);
            wrf32(sp - 4u, fr0);
            r2 = rd32(sp + 0x10u);
            r12 = r12 + r2;
            fr0 = callf(0x8c0612ccu, r12, sp + 0x6cu);
            fr4 = rdf32(sp - 4u);
            fr4 = fr4 - fr0;
            fr3 = rdf32(sp + 0x18u);
            if (fr3 > fr4) {
                wrf32(sp + 0x18u, fr4);
                cp12(sp + 0x78u, r12);
            }
            r13 = r13 + 1u;
        }

        /* LAB_8c080034 */
        fr3 = 0.0f;
        fr2 = rdf32(sp + 0x18u);
        if (!(fr2 > fr3)) {
            r2 = rd32(sp);
            fr1 = rdf32(r2 + 0x18u);
            if (fr2 > fr1) {
                rec(rd32(sp), rdf32(sp + 0x18u), sp);
            }
        }

        /* LAB_8c080072 */
        wr32(sp + 0x1cu, rd32(sp + 0x1cu) - 0x400u);
    }

    return;
}
