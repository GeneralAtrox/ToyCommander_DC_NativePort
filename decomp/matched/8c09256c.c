#include "tc_rt.h"

/* fabs: clears the sign bit only (touches bits, no arithmetic). */
static f32 f_abs(f32 x)
{
    union { f32 f; u32 u; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Call with integer args r4, r5 (others unused by these callees); returns fr0. */
static f32 call_f(u32 target, u32 a4, u32 a5, u32 sp)
{
    TcArgs t;
    u32 i;
    t.r[0] = a4;
    t.r[1] = a5;
    t.r[2] = 0u;
    t.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    return tc_callf(target, &t);
}

/* Call with integer args r4, r5; returns r0. */
static u32 call_u(u32 target, u32 a4, u32 a5, u32 sp)
{
    TcArgs t;
    u32 i;
    t.r[0] = a4;
    t.r[1] = a5;
    t.r[2] = 0u;
    t.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    return tc_call(target, &t);
}

void fn_8c09256c(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s0, u32 param_s1, u32 param_s2, u32 param_s3, f32 param_fr4, f32 param_fr5)
{
    const u32 E = 0x8cffe000u;
    u32 r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u, r8 = 0u, r9 = 0u;
    u32 r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u, sp = 0u, v1 = 0u, v3 = 0u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    f32 fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;

    (void)param_s0;
    (void)param_s1;
    (void)param_s2;
    (void)param_s3;

    /* prologue: push r13,r12,r11,r10,r9,r8,PR; r15 -= 0xb0 */
    r13 = sh4_r(13);
    wr32(E - 4u, r13);
    r12 = sh4_r(12);
    wr32(E - 8u, r12);
    r11 = sh4_r(11);
    wr32(E - 12u, r11);
    r10 = sh4_r(10);
    wr32(E - 16u, r10);
    r9 = sh4_r(9);
    wr32(E - 20u, r9);
    r8 = sh4_r(8);
    wr32(E - 24u, r8);
    wr32(E - 28u, 0u);            /* PR: no runtime helper for PR */
    sp = E - 0xccu;               /* frame base F */

    r8 = param_r4;
    r9 = param_r5;
    r10 = param_r6;
    wr32(sp + 0x18u, param_r7);
    r13 = rd32(sp + 0xccu);       /* s0 at entry */
    r12 = rd32(sp + 0xd4u);       /* s2 */
    r7 = sp + 0xa4u;
    r3 = rd32(sp + 0xd8u);        /* s3 */
    r5 = r12;
    r6 = r7 + 8u;
    wr32(sp, r3);
    wrf32(sp + 0x1cu, param_fr4);
    wrf32(sp + 0x38u, param_fr5);
    r4 = rd32(sp);

    /* 0x8c0925a8: vector difference, store to frame */
    fr6 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r5); r5 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    fr9 = fr9 - fr6;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr8);
    r5 = r13;
    wrf32(r7, fr9);
    r4 = rd32(sp + 0xd0u);

    /* 0x8c0925c6 */
    fr7 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    fr9 = fr9 - fr7;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr8 = fr8 - fr6;
    r7 = sp + 0x98u;
    fr5 = fr5 - fr4;
    r5 = sp + 0x98u;
    r6 = r7 + 8u;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr8);
    wrf32(r7, fr9);
    fr0 = call_f(0x8c0612ccu, sp + 0xa4u, sp + 0x98u, sp);

    /* 0x8c0925f2 */
    fr3 = 0.0f;
    wrf32(sp + 0x20u, fr0);       /* delay slot: always executed */
    if (!(fr3 > fr0)) goto L_26e8;

    /* 0x8c0925fc */
    r4 = r12;
    r5 = r13;
    fr8 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    fr8 = fr8 - fr7;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;
    r7 = sp + 0x8cu;
    r5 = sp + 0xa4u;
    r6 = r7 + 8u;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0xa4u, sp);

    /* 0x8c09262a */
    fr2 = 0.0f;
    fr3 = rdf32(sp + 0x20u);
    fr0 = fr0 / fr3;
    wrf32(sp + 0x0cu, fr0);       /* delay slot: always executed */
    if (!(fr2 > fr0)) goto L_263e;
    goto L_c8;

    /* 0x8c09263e (LAB_8c09263e) */
L_263e:
    r5 = sp + 0x98u;
    r4 = r13;
    fr8 = rdf32(r4); r4 += 4u;
    fr0 = rdf32(sp + 0x0cu);
    fr6 = rdf32(r5); r5 += 4u;
    r7 = sp + 0x5cu;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r5); r5 += 4u;
    fr8 = fr8 + fr0 * fr6;        /* fmac fr0,fr6,fr8 */
    fr5 = rdf32(r4);
    r6 = r7;
    fr4 = rdf32(r5);
    fr9 = fr9 + fr0 * fr7;        /* fmac fr0,fr7,fr9 */
    r6 = r7 + 8u;
    fr5 = fr5 + fr0 * fr4;        /* fmac fr0,fr4,fr5 */
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    fr0 = call_f(0x8c061378u, sp + 0x5cu, r12, sp);

    fr3 = rdf32(sp + 0x1cu);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    if (fr2 > fr0) goto L_2682;
    goto L_c8;

    /* 0x8c092682 (LAB_8c092682) */
L_2682:
    r4 = sp + 0x5cu;
    r6 = r10;
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r6); r6 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r6); r6 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    r7 = sp + 0x8cu;
    fr5 = fr5 - fr4;
    r5 = r7 + 8u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r5 = rd32(sp + 0x18u);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, r5, sp);
    fr3 = rdf32(r9);
    fr4 = fr0;
    if (fr3 > fr4) goto L_26bc;
    goto L_aec;

    /* 0x8c0926bc (LAB_8c0926bc) */
L_26bc:
    r2 = sp + 0x5cu;
    wrf32(r9, fr4);
    v3 = rd32(r2);
    v1 = rd32(r2 + 4u);
    wr32(r8, v3);
    wr32(r8 + 4u, v1);
    v3 = rd32(r2 + 8u);
    wr32(r8 + 8u, v3);
    goto L_aec;

    /* 0x8c0926e8 (LAB_8c0926e8, false branch of the first test) */
L_26e8:
    fr2 = rdf32(sp + 0x20u);
    if (!(fr2 > fr3)) goto L_c8;

    /* 0x8c0926f0 */
    r4 = rd32(sp);
    r5 = r13;
    fr7 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    fr9 = fr9 - fr7;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    r7 = sp + 0x8cu;
    r5 = sp + 0xa4u;
    r6 = r7 + 8u;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr8);
    wrf32(r7, fr9);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0xa4u, sp);

    /* 0x8c09271e */
    fr2 = 0.0f;
    fr3 = rdf32(sp + 0x20u);
    fr0 = fr0 / fr3;
    wrf32(sp + 0x14u, fr0);       /* delay slot: always executed */
    if (fr2 > fr0) goto L_c8;

    /* 0x8c09272e */
    r5 = sp + 0x98u;
    r4 = r13;
    fr9 = rdf32(r4); r4 += 4u;
    fr0 = rdf32(sp + 0x14u);
    fr6 = rdf32(r5); r5 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    r7 = sp + 0x5cu;
    fr7 = rdf32(r5); r5 += 4u;
    fr9 = fr9 + fr0 * fr6;        /* fmac fr0,fr6,fr9 */
    fr5 = rdf32(r4);
    r6 = r7;
    fr4 = rdf32(r5);
    fr8 = fr8 + fr0 * fr7;        /* fmac fr0,fr7,fr8 */
    r6 = r7 + 8u;
    fr5 = fr5 + fr0 * fr4;        /* fmac fr0,fr4,fr5 */
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr8);
    wrf32(r7, fr9);
    fr0 = call_f(0x8c061378u, sp + 0x5cu, rd32(sp), sp);

    fr3 = rdf32(sp + 0x38u);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    if (!(fr2 > fr0)) goto L_c8;

    /* 0x8c09276e */
    r4 = sp + 0x5cu;
    r6 = r10;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r6); r6 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r6); r6 += 4u;
    fr9 = fr9 - fr7;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    r7 = sp + 0x8cu;
    r5 = r7 + 8u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r5 = rd32(sp + 0x18u);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, r5, sp);
    fr3 = rdf32(r9);
    fr4 = fr0;
    if (fr3 > fr4) goto L_27a8;
    goto L_aec;

    /* 0x8c0927a8 (LAB_8c0927a8) */
L_27a8:
    r2 = sp + 0x5cu;
    wrf32(r9, fr4);
    v3 = rd32(r2);
    v1 = rd32(r2 + 4u);
    wr32(r8, v3);
    wr32(r8 + 4u, v1);
    v3 = rd32(r2 + 8u);
    wr32(r8 + 8u, v3);
    goto L_aec;

    /* 0x8c0927c8 (LAB_8c0927c8) */
L_c8:
    fr0 = call_f(0x8c0612e4u, sp + 0xa4u, 0u, sp);
    wrf32(sp + 0x3cu, fr0);
    (void)call_u(0x8c062310u, sp + 0x68u, sp + 0xa4u, sp);

    fr3 = rdf32(sp + 0x1cu);
    fr2 = rdf32(sp + 0x38u);
    fr1 = rdf32(sp + 0x3cu);
    fr2 = fr2 - fr3;
    fr1 = sh4_fsrra(fr1);
    fr2 = fr2 * fr1;
    wrf32(sp + 0x40u, fr2);
    fr0 = call_f(0x8c0612ccu, sp + 0x98u, sp + 0x68u, sp);
    wrf32(sp + 0x2cu, fr0);
    fr0 = call_f(0x8c0612ccu, sp + 0x98u, sp + 0x74u, sp);
    wrf32(sp + 0x28u, fr0);
    fr0 = call_f(0x8c0612ccu, sp + 0x98u, sp + 0x80u, sp);

    /* 0x8c09281c */
    wrf32(sp + 0x4cu, fr0);
    r4 = r13;
    r5 = r12;
    fr7 = rdf32(r5); r5 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    r7 = sp + 0x8cu;
    r6 = r7 + 8u;
    fr8 = fr8 - fr7;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr9 = fr9 - fr6;
    r5 = sp + 0x68u;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0x68u, sp);
    wrf32(sp + 0x34u, fr0);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0x74u, sp);
    wrf32(sp + 0x30u, fr0);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0x80u, sp);

    /* 0x8c09286a */
    fr6 = fr0;
    fr3 = rdf32(sp + 0x2cu);
    fr7 = fr3;
    fr7 = fr7 * fr3;
    fr3 = rdf32(sp + 0x28u);
    fr5 = fr3;
    fr5 = fr5 * fr3;
    fr3 = rdf32(sp + 0x4cu);
    fr4 = rdf32(sp + 0x40u);
    fr4 = fr4 * fr3;
    fr7 = fr7 + fr5;
    fr8 = fr4;
    fr8 = fr8 * fr4;
    fr7 = fr7 - fr8;
    wrf32(sp + 0x08u, fr7);
    fr0 = rdf32(sp + 0x34u);
    fr3 = rdf32(sp + 0x2cu);
    fr3 = fr3 * fr0;
    fr0 = fr6;
    sp = sp - 4u;                 /* fmov.s fr3,@-r15 */
    wrf32(sp, fr3);
    fr3 = rdf32(sp + 0x20u);
    fr2 = rdf32(sp + 0x44u);
    fr3 = fr3 + fr0 * fr2;        /* fmac fr0,fr2,fr3 */
    fr1 = fr3;
    wrf32(sp + 0x48u, fr3);
    fr2 = rdf32(sp + 0x44u);
    fr0 = rdf32(sp + 0x50u);
    fr1 = fr1 * fr2;
    fr3 = rdf32(sp);              /* fmov.s @r15+,fr3 */
    sp = sp + 4u;
    fr1 = fr1 * fr0;
    fr0 = rdf32(sp + 0x30u);
    fr3 = fr3 - fr1;
    fr1 = rdf32(sp + 0x28u);
    fr3 = fr3 + fr0 * fr1;        /* fmac fr0,fr1,fr3 */
    wrf32(sp + 0x24u, fr3);

    /* 0x8c0928d0 */
    fr1 = rdf32(sp + 0x34u);
    fr3 = rdf32(sp + 0x30u);
    fr5 = fr1;
    fr5 = fr5 * fr1;
    fr6 = fr3;
    fr6 = fr6 * fr3;
    fr3 = rdf32(sp + 0x44u);
    fr4 = fr3;
    fr4 = fr4 * fr3;
    fr5 = fr5 + fr6;
    fr3 = fr4;
    fr4 = fr5;
    fr4 = fr4 - fr3;
    fr3 = rdf32(sp + 0x24u);
    fr1 = rdf32(sp + 0x08u);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    fr1 = fr1 * fr4;
    fr5 = rdf32(0x8c092980u);     /* mova + fmov.s @r0,fr5 literal load */
    fr4 = fr2;
    fr4 = fr4 - fr1;
    fr2 = f_abs(fr4);
    fr3 = 0.0f;                   /* delay slot of bf/s */
    if (fr5 > fr2) {
        fr4 = 0.0f;
    }
    if (fr4 > fr3) goto L_2918;
    goto L_aec;

    /* 0x8c092918 */
L_2918:
    fr3 = rdf32(sp + 0x08u);
    fr3 = f_abs(fr3);
    if (fr5 > fr3) goto L_aec;

    /* 0x8c092926 */
    fr2 = 1.0f;
    fr3 = rdf32(sp + 0x08u);
    fr4 = sh4_fsqrt_rm(fr4);
    fr2 = fr2 / fr3;
    fr1 = fr4;
    wrf32(sp + 0x08u, fr2);
    wrf32(sp + 0x48u, fr4);
    fr3 = rdf32(sp + 0x24u);
    fr1 = fr1 - fr3;
    fr1 = fr1 * fr2;
    fr2 = 0.0f;
    wrf32(sp + 0x10u, fr1);       /* delay slot: always executed */
    if (!(fr2 > fr1)) goto L_2950;
    goto L_aec;

    /* 0x8c092950 */
L_2950:
    r4 = r13;
    r5 = sp + 0x98u;
    r7 = sp + 0x5cu;
    r6 = r7 + 8u;
    wrf32(sp + 0x10u, fr1);
    fr9 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    fr8 = rdf32(r4); r4 += 4u;
    fr5 = rdf32(r4);
    /* 0x8c092984 */
    fr7 = rdf32(r5); r5 += 4u;
    r4 = sp;
    fr0 = fr1;
    fr9 = fr9 + fr0 * fr6;        /* fmac fr0,fr6,fr9 */
    fr4 = rdf32(r5);
    fr8 = fr8 + fr0 * fr7;        /* fmac fr0,fr7,fr8 */
    r4 = sp + 0x5cu;
    r5 = r12;
    fr5 = fr5 + fr0 * fr4;        /* fmac fr0,fr4,fr5 */
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr8);
    wrf32(r7, fr9);
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r5); r5 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    fr9 = fr9 - fr7;
    r7 = sp + 0x8cu;
    fr5 = fr5 - fr4;
    r5 = sp + 0xa4u;
    r6 = r7 + 8u;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0xa4u, sp);
    fr3 = 0.0f;
    fr4 = fr0;
    if (!(fr4 > fr3)) goto L_2a1e;
    fr2 = rdf32(sp + 0x3cu);
    if (!(fr2 > fr4)) goto L_2a1e;

    /* 0x8c0929d6 */
    r4 = sp + 0x5cu;
    r6 = r10;
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r6); r6 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r6); r6 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    r7 = sp + 0x8cu;
    fr5 = fr5 - fr4;
    r5 = r7 + 8u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r5 = rd32(sp + 0x18u);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, r5, sp);
    fr3 = rdf32(r9);
    fr4 = fr0;
    if (!(fr3 > fr4)) goto L_2a1e;
    r2 = sp + 0x5cu;
    wrf32(r9, fr4);
    v3 = rd32(r2);
    v1 = rd32(r2 + 4u);
    wr32(r8, v3);
    wr32(r8 + 4u, v1);
    v3 = rd32(r2 + 8u);
    wr32(r8 + 8u, v3);

    /* 0x8c092a1e (LAB_8c092a1e) */
L_2a1e:
    fr3 = rdf32(sp + 0x24u);
    fr2 = rdf32(sp + 0x48u);
    fr3 = -fr3;
    fr3 = fr3 - fr2;
    fr1 = rdf32(sp + 0x08u);
    fr2 = 0.0f;
    fr3 = fr3 * fr1;
    wrf32(sp + 0x04u, fr3);       /* delay slot: always executed */
    if (fr2 > fr3) goto L_aec;

    /* 0x8c092a3a */
    r6 = sp + 0x98u;
    r4 = r13;
    fr8 = rdf32(r4); r4 += 4u;
    fr0 = rdf32(sp + 0x04u);
    fr7 = rdf32(r6); r6 += 4u;
    r7 = sp + 0x50u;
    fr9 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r6); r6 += 4u;
    fr8 = fr8 + fr0 * fr7;        /* fmac fr0,fr7,fr8 */
    fr5 = rdf32(r4);
    r5 = r7;
    fr4 = rdf32(r6);
    fr9 = fr9 + fr0 * fr6;        /* fmac fr0,fr6,fr9 */
    r5 = r7 + 8u;
    r4 = sp;
    fr5 = fr5 + fr0 * fr4;        /* fmac fr0,fr4,fr5 */
    r4 = sp + 0x50u;
    r6 = r12;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    fr9 = rdf32(r4); r4 += 4u;
    r7 = sp + 0x8cu;
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r6); r6 += 4u;
    fr5 = rdf32(r4);
    r5 = r7 + 8u;
    fr7 = rdf32(r6); r6 += 4u;
    fr9 = fr9 - fr6;
    fr4 = rdf32(r6);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, sp + 0xa4u, sp);
    fr3 = 0.0f;
    fr4 = fr0;
    if (!(fr4 > fr3)) goto L_aec;
    fr2 = rdf32(sp + 0x3cu);
    if (!(fr2 > fr4)) goto L_aec;

    /* 0x8c092aa4 */
    r4 = sp + 0x50u;
    r6 = r10;
    fr8 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r6); r6 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr7 = rdf32(r6); r6 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    r7 = sp + 0x8cu;
    fr5 = fr5 - fr4;
    r5 = r7 + 8u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r5 = rd32(sp + 0x18u);
    fr0 = call_f(0x8c0612ccu, sp + 0x8cu, r5, sp);
    fr3 = rdf32(r9);
    fr4 = fr0;
    if (!(fr3 > fr4)) goto L_aec;
    r2 = sp + 0x50u;
    wrf32(r9, fr4);
    v3 = rd32(r2);
    v1 = rd32(r2 + 4u);
    wr32(r8, v3);
    wr32(r8 + 4u, v1);
    v3 = rd32(r2 + 8u);
    wr32(r8 + 8u, v3);

    /* 0x8c092aec: epilogue (pops are not observable here) */
L_aec:
    return;
}
