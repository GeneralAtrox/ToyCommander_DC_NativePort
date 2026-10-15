#include "tc_rt.h"

static TcArgs zero_args(void)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    return a;
}

/* Fill the callee's stack arguments: the words at @(0,r15).. at the call (base = r15 at the jsr). */
static void stack_args(TcArgs *a, u32 base, u32 n)
{
    u32 i;
    for (i = 0u; i < n; i++) {
        a->s[i] = rd32(base + 4u * i);
    }
}

u32 fn_8c0774cc(void)
{
    const u32 e = 0x8cffe000u;   /* r15 at entry */
    const u32 sp = e - 0xf4u;    /* r15 after the 7 pushes and the sub of 0xd8 */
    TcArgs a;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 macl = 0u;
    s32 fpul = 0;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 prod = 0.0f;

    /* prologue: mov.l r13,r12,r11,r10,r9,r8 pushed (PR at e-28 is not modelled) */
    wr32(e - 4u, sh4_r(13));
    wr32(e - 8u, sh4_r(12));
    wr32(e - 12u, sh4_r(11));
    wr32(e - 16u, sh4_r(10));
    wr32(e - 20u, sh4_r(9));
    wr32(e - 24u, sh4_r(8));

    r10 = 0u;
    a = zero_args();
    r0 = tc_call(rd32(0x8c0fc468u), &a);
    wr32(sp + 0x1cu, r0);

    fr2 = 1.0f;
    fr2 = fr2 + fr2;
    r3 = 0x8c0fcdf8u;
    fr3 = rdf32(r3);
    r2 = 0x8c0fc430u;
    wrf32(sp + 0x20u, fr3);
    fr3 = fr3 * fr2;
    fr1 = rdf32(r2);
    fr0 = rdf32(0x8c07757cu);
    fr1 = fr1 / fr3;
    r5 = 0x8c0a2794u;
    fr1 = fr1 + fr0;
    fr0 = rdf32(sp + 0x20u);
    fr3 = rdf32(0x8c077580u);
    fr1 = fr1 * fr0;
    fr0 = fr2;
    prod = fr0 * fr1;
    fr3 = fr3 + prod;
    fr1 = rdf32(sp + 0x20u);
    fr3 = fr3 / fr1;
    fpul = sh4_ftrc(fr3);
    r6 = (u32)fpul;
    a = zero_args();
    a.r[0] = rd32(sp + 0xf4u);
    a.r[1] = r5;
    a.r[2] = r6;
    r8 = tc_call(0x8c06e6f0u, &a);

    if (r8 == 0u) {
        return 0u;
    }

    /* 8c07752e..8c077548: choose the start of the pointer walk */
    r4 = e + 4u;
    if ((r4 & 3u) != 0u) {
        r4 = e + 8u;
    }
    r7 = 10u;
    for (;;) {
        r6 = r4 + 4u;
        if ((r6 & 3u) == 0u) {
            r4 = r6;
        } else {
            r4 = r4 + 8u;
        }
        r13 = r4 - 4u;
        if ((r13 & 3u) == 0u) {
            r3 = r13;
        } else {
            r3 = r4 - 8u;
        }
        r6 = rd32(r3);
        if (r6 == 0u) {
            break;
        }
        wr32(sp + 0x24u + 4u * r10, r6);
        r10 = r10 + 1u;
        if (r10 >= r7) {
            break;
        }
    }

    /* 8c0775a6: fr3 = (float)(s32)[r8+0xc], plus 2^32 when negative */
    r3 = rd32(r8 + 0xcu);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    if ((s32)r3 < 0) {
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }

    r1 = 0x8c0fcdf8u;
    r0 = 0x8c07765cu;
    fr1 = 1.0f;
    fr1 = fr1 + fr1;
    fr4 = rdf32(r1);
    r12 = 1u;
    fr2 = rdf32(r0);
    r7 = 0u;
    fr0 = fr4;
    prod = fr0 * fr3;
    fr2 = prod + fr2;
    fr3 = fr4;
    fr3 = fr3 * fr1;
    r2 = 0xffcfcf27u;
    r9 = 0xff7b7bdbu;
    r5 = 0x8c0a2790u;
    fr2 = fr2 / fr3;
    fpul = sh4_ftrc(fr2);
    r3 = (u32)fpul + 2u;
    wr32(sp, r3);
    r4 = rd32(r8 + 8u);
    r6 = r4 + ((r4 > 1u) ? 1u : 0u);
    r6 = r6 + 2u;

    /* call 0x8c07a718 */
    wr32(sp - 4u, r2);
    wr32(sp - 8u, r9);
    wr32(sp - 12u, r5);
    a = zero_args();
    a.r[0] = sp + 0x4cu;
    a.r[1] = rd32(sp);
    a.r[2] = r6;
    a.r[3] = r7;
    stack_args(&a, sp - 12u, 3u);
    (void)tc_call(0x8c07a718u, &a);

    r3 = rd32(r8 + 8u);
    r11 = 0xffffff57u;
    if (r3 > 1u) {
        /* 8c077604 */
        r3 = rd32(r8 + 8u);
        r13 = 0u;
        if (r13 < r3) {
            for (;;) {
                r0 = r13 << 2;
                r3 = rd32(r8 + 4u);
                r2 = rd32(r3 + r0);
                r4 = sp + 0x4cu;
                r6 = r12;
                r5 = r10 + r13;
                r5 = r5 + 1u;
                r3 = 0x20000040u;
                r7 = r13 + 1u;
                wr32(sp + 8u, r2);
                wr32(sp + 4u, r3);
                wr32(sp - 4u, r11);
                wr32(sp - 8u, r9);
                wr32(sp - 12u, r2);
                r3 = rd32(sp + 4u);
                wr32(sp - 16u, r3);
                wr32(sp - 20u, r6);
                r3 = rd32(sp);
                wr32(sp - 24u, r3);
                a = zero_args();
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0u;
                a.r[3] = r7;
                stack_args(&a, sp - 24u, 6u);
                (void)tc_call(0x8c07a4c8u, &a);
                r13 = r13 + 1u;
                r2 = rd32(r8 + 8u);
                if (r13 >= r2) {
                    break;
                }
            }
        }
    } else {
        /* 8c077678 */
        r6 = rd32(r8 + 4u);
        r7 = 0x20000040u;
        r5 = 2u;
        r6 = rd32(r6);
        r4 = sp + 0x4cu;
        wr32(sp - 4u, r11);
        wr32(sp - 8u, r9);
        wr32(sp - 12u, r6);
        wr32(sp - 16u, r7);
        r7 = 0u;
        wr32(sp - 20u, r5);
        r6 = r7;
        r3 = rd32(sp);
        wr32(sp - 24u, r3);
        a = zero_args();
        a.r[0] = r4;
        a.r[1] = 1u;
        a.r[2] = r6;
        a.r[3] = r7;
        stack_args(&a, sp - 24u, 6u);
        (void)tc_call(0x8c07a4c8u, &a);
    }

    /* 8c07769e: call 0x8c067d18 (r0 = r10, r1 = [sp]) */
    r1 = rd32(sp);
    r0 = r10;
    a = zero_args();
    a.rlo[0] = r10;
    a.rlo[1] = r1;
    r0 = tc_call(0x8c067d18u, &a);
    wr32(sp + 4u, r0);
    r3 = r10 - 1u;
    r1 = r3;
    wr32(sp + 0x14u, r3);
    r13 = 0u;
    r2 = rd32(sp + 4u);
    r0 = rd32(sp);
    macl = r2 * r1;
    r2 = macl;
    r0 = r0 - r2;
    wr32(sp + 0x10u, r0);

    if (r10 != 0u) {
        for (;;) {
            wr32(sp, 0xa0000040u);
            r3 = rd32(sp + 0x14u);
            if (r13 == r3) {
                /* 8c0776d2: last iteration */
                r1 = r13 << 2;
                r1 = r1 + sp + 0x24u;
                r2 = rd32(r1);
                r5 = r13 + 1u;
                wr32(sp + 0xcu, r2);
                r4 = sp + 0x4cu;
                wr32(sp + 8u, r12);
                r6 = rd32(sp + 4u);
                r7 = rd32(sp + 0x74u);
                wr32(sp - 4u, r11);
                wr32(sp - 8u, r9);
                r7 = r7 - 1u;
                r2 = rd32(sp + 0xcu);
                macl = r6 * r13;
                wr32(sp - 12u, r2);
                r1 = rd32(sp);
                wr32(sp - 16u, r1);
                r2 = rd32(sp + 8u);
                r6 = macl;
                wr32(sp - 20u, r2);
                r1 = rd32(sp + 0x10u);
                wr32(sp - 24u, r1);
                a = zero_args();
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                stack_args(&a, sp - 24u, 6u);
                (void)tc_call(0x8c07989cu, &a);
            } else {
                /* 8c077712 */
                r2 = (r13 << 2) + sp + 0x24u;
                wr32(sp + 0xcu, r2);
                r1 = rd32(sp + 0x74u);
                r1 = r1 - 1u;
                wr32(sp + 8u, r1);
                if (r13 != 0u) {
                    /* 8c07776c */
                    r3 = rd32(r2);
                    r5 = r13 + 1u;
                    wr32(sp + 0x18u, r3);
                    r4 = sp + 0x4cu;
                    wr32(sp + 0xcu, r12);
                    r7 = rd32(sp + 4u);
                    wr32(sp + 8u, r1);
                    r6 = rd32(sp + 4u);
                    wr32(sp - 4u, r11);
                    wr32(sp - 8u, r9);
                    r3 = rd32(sp + 0x18u);
                    macl = r6 * r13;
                    wr32(sp - 12u, r3);
                    r1 = rd32(sp);
                    wr32(sp - 16u, r1);
                    r3 = rd32(sp + 0xcu);
                    r6 = macl;
                    wr32(sp - 20u, r3);
                    wr32(sp - 24u, r7);
                    r7 = rd32(sp + 8u);
                    a = zero_args();
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    stack_args(&a, sp - 24u, 6u);
                    (void)tc_call(0x8c07989cu, &a);
                } else {
                    /* 8c07772a */
                    r0 = 0xffc70000u;
                    r5 = r13 + 1u;
                    wr32(sp - 4u, r11);
                    wr32(sp - 8u, r0);
                    r7 = r1;
                    r3 = rd32(sp + 0xcu);
                    r2 = rd32(r3);
                    wr32(sp - 12u, r2);
                    r0 = rd32(sp);
                    wr32(sp - 16u, r0);
                    wr32(sp - 20u, r12);
                    r3 = rd32(sp + 4u);
                    wr32(sp - 24u, r3);
                    r6 = rd32(sp + 4u);
                    macl = r6 * r13;
                    r6 = macl;
                    r4 = sp + 0x4cu;
                    a = zero_args();
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    stack_args(&a, sp - 24u, 6u);
                    (void)tc_call(0x8c07989cu, &a);
                }
            }
            r13 = r13 + 1u;
            if (r13 >= r10) {
                break;
            }
        }
    }

    /* 8c0777a6 */
    r0 = 0x8c077880u;
    fr5 = rdf32(0x8c077880u);
    fr4 = fr5;
    a = zero_args();
    a.r[0] = sp + 0x4cu;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    (void)tc_call(0x8c07c964u, &a);

    r4 = 0x8c077446u;
    wr32(sp + 0xc8u, r4);
    a = zero_args();
    a.r[0] = sp + 0x4cu;
    a.r[1] = 1u;
    (void)tc_call(0x8c076ac2u, &a);

    a = zero_args();
    a.r[0] = sp + 0x4cu;
    a.r[1] = 1u;
    a.r[2] = r10;
    (void)tc_call(0x8c077a96u, &a);

    r3 = rd32(sp + 0x1cu);
    if (r3 != 0u) {
        a = zero_args();
        a.r[0] = sp + 0x4cu;
        a.r[1] = 1u;
        a.r[2] = r10;
        (void)tc_call(rd32(0x8c0fc464u), &a);
    }

    a = zero_args();
    a.r[0] = sp + 0x4cu;
    (void)tc_call(0x8c077c30u, &a);

    a = zero_args();
    a.r[0] = sp + 0x4cu;
    a.r[1] = 1u;
    r0 = tc_call(0x8c077ab2u, &a);
    r13 = r0;
    if ((s32)r13 < 1 || (s32)r13 > (s32)r10) {
        r13 = r10;
    }

    a = zero_args();
    a.r[0] = sp + 0x4cu;
    (void)tc_call(0x8c07abe0u, &a);

    r2 = rd32(sp + 0x1cu);
    if (r2 != 0u) {
        a = zero_args();
        (void)tc_call(rd32(0x8c0fc460u), &a);
    }

    a = zero_args();
    a.r[0] = r8;
    (void)tc_call(0x8c06e926u, &a);

    return r13;
}
