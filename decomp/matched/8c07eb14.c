#include "tc_rt.h"

static u32 cu(u32 target, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4)
{
    TcArgs a;
    u32 i;
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.fr[0] = f4;
    for (i = 1u; i < 8u; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return tc_call(target, &a);
}

static f32 cf(u32 target, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4)
{
    TcArgs a;
    u32 i;
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.fr[0] = f4;
    for (i = 1u; i < 8u; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return tc_callf(target, &a);
}

/* the copy block: fmov fr,@(0x10,r15), then copy 3 words from @(0x30,r15) to @(r3) */
static void cpy(u32 sp, f32 v)
{
    u32 dst;
    u32 w;
    wrf32(sp + 0x10u, v);
    dst = rd32(sp + 4u);
    w = rd32(sp + 0x30u);
    wr32(dst, w);
    w = rd32(sp + 0x34u);
    wr32(dst + 4u, w);
    w = rd32(sp + 0x38u);
    wr32(dst + 8u, w);
}

void fn_8c07eb14(u32 param_r4, u32 param_r5, s32 param_r6, u32 param_r7, f32 param_fr4)
{
    u32 r1 = 0u, r2 = 0u, r3 = 0u;
    u32 r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u, r8 = 0u, r9 = 0u;
    u32 r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    u32 sp = 0u, t = 0u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    f32 fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;

    /* prologue: frame at 0x8cffdfa8 (saved registers not modelled) */
    sp = 0x8cffdfa8u;
    r4 = param_r4;
    r5 = param_r5;
    r6 = (u32)param_r6;
    r7 = param_r7;
    fr4 = param_fr4;

    wr32(sp + 4u, r4);
    wr32(sp + 0u, r5);
    wrf32(sp + 0x24u, fr4);
    wr32(sp + 0xcu, r6);
    wr32(sp + 8u, r7);
    r13 = rd32(sp + 0xcu);
    r3 = r13 + 0x30u;
    r1 = r13 + 0x54u;
    r2 = r13;
    wr32(sp + 0x14u, r3);
    r8 = r13;
    r2 = r2 + 0x24u;
    r5 = r13;
    r8 = r8 + 0xcu;
    wr32(sp + 0x18u, r2);
    wr32(sp + 0x1cu, r1);
    r6 = rd32(sp + 8u);
    r4 = rd32(sp + 0u);
    t = cu(0x8c07f17cu, sp, r4, r5, r6, r7, fr4);
    if (t != 0u) {
        goto L_eb5a;
    }
    goto L_ec9c;

L_eb5a:
    r13 = rd32(sp + 8u);
    r13 = r13 + 0xcu;
    wr32(sp + 8u, r13);
    r13 = r13 - 0xcu;
    r5 = r13;
    r4 = rd32(sp + 0xcu);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    r5 = r13;
    sp = sp - 4u;
    wrf32(sp, fr0);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    fr3 = rdf32(sp);
    sp = sp + 4u;
    fr3 = fr3 - fr0;
    wrf32(sp + 0x20u, fr3);
    r5 = rd32(sp + 8u);
    r4 = rd32(sp + 0x14u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    fr4 = rdf32(sp);
    sp = sp + 4u;
    fr4 = fr4 - fr0;
    fr3 = rdf32(sp + 0x20u);
    if (fr3 > fr4) {
        wrf32(sp + 0x20u, fr4);
        r13 = rd32(sp + 8u);
    }

    /* 8c07eba0 */
    r3 = rd32(sp + 8u);
    r3 = r3 + 0xcu;
    r5 = r3;
    wr32(sp + 8u, r3);
    r4 = rd32(sp + 0x14u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    fr4 = rdf32(sp);
    sp = sp + 4u;
    fr4 = fr4 - fr0;
    fr3 = rdf32(sp + 0x20u);
    if (fr3 > fr4) {
        wrf32(sp + 0x20u, fr4);
        r13 = rd32(sp + 8u);
    }

    /* 8c07ebca */
    r3 = rd32(sp + 8u);
    r3 = r3 + 0xcu;
    r5 = r3;
    wr32(sp + 8u, r3);
    r4 = rd32(sp + 0x18u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    fr4 = rdf32(sp);
    sp = sp + 4u;
    fr4 = fr4 - fr0;
    fr3 = rdf32(sp + 0x20u);
    if (fr3 > fr4) {
        wrf32(sp + 0x20u, fr4);
        r13 = rd32(sp + 8u);
    }

    /* 8c07ebf4 */
    r3 = rd32(sp + 8u);
    r3 = r3 + 0xcu;
    r5 = r3;
    wr32(sp + 8u, r3);
    r4 = r8;
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    fr4 = rdf32(sp);
    sp = sp + 4u;
    fr4 = fr4 - fr0;
    fr3 = rdf32(sp + 0x20u);
    if (fr3 > fr4) {
        wrf32(sp + 0x20u, fr4);
        r13 = rd32(sp + 8u);
    }

    /* 8c07ec1e */
    r3 = rd32(sp + 8u);
    r3 = r3 + 0xcu;
    r5 = r3;
    wr32(sp + 8u, r3);
    r4 = rd32(sp + 0x1cu);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    fr4 = rdf32(sp);
    sp = sp + 4u;
    fr4 = fr4 - fr0;
    fr3 = rdf32(sp + 0x20u);
    if (fr3 > fr4) {
        wrf32(sp + 0x20u, fr4);
        r13 = rd32(sp + 8u);
    }

    /* 8c07ec48 */
    r4 = rd32(sp + 0u);
    r6 = r13;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr0 = rdf32(sp + 0x20u);
    fr5 = rdf32(r4);
    r4 = r13;
    fr4 = rdf32(r6);
    fr8 = fr0 * fr7 + fr8;
    r7 = rd32(sp + 4u);
    fr9 = fr0 * fr6 + fr9;
    fr5 = fr0 * fr4 + fr5;
    r5 = r7;
    r5 = r5 + 8u;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    fr7 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = rd32(sp + 4u);
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 0xcu;
    fr7 = -fr7;
    fr4 = rdf32(r4);
    r5 = r6;
    r5 = r5 + 8u;
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr7);
    fr3 = rdf32(sp + 0x20u);
    fr2 = rdf32(sp + 0x24u);
    r2 = rd32(sp + 4u);
    fr2 = fr2 + fr3;
    wrf32(r2 + 0x18u, fr2);
    return;

L_ec9c:
    r3 = rd32(sp + 8u);
    r6 = r8;
    r9 = rd32(sp + 0xcu);
    sp = sp - 4u;
    wr32(sp, r3);
    r2 = rd32(sp + 0x1cu);
    r9 = r9 + 0x18u;
    r7 = r9;
    sp = sp - 4u;
    wr32(sp, r2);
    r5 = rd32(sp + 0x14u);
    r4 = rd32(sp + 8u);
    t = cu(0x8c07f408u, sp, r4, r5, r6, r7, fr4);
    sp = sp + 8u;
    if (t == 0u) {
        goto L_ecf2;
    }

    /* 8c07ecba */
    r4 = rd32(sp + 8u);
    r6 = rd32(sp + 4u);
    fr7 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 0xcu;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    r5 = r5 + 8u;
    fr7 = -fr7;
    fr6 = rdf32(r4);
    fr5 = -fr5;
    fr4 = fr6;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr7);
    r5 = rd32(sp + 4u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 8u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0x10u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    goto L_ee7a;

L_ecf2:
    r12 = rd32(sp + 8u);
    r7 = r8;
    r11 = rd32(sp + 0xcu);
    r12 = r12 + 0xcu;
    sp = sp - 4u;
    wr32(sp, r12);
    r11 = r11 + 0x3cu;
    r3 = rd32(sp + 0x10u);
    r6 = r11;
    sp = sp - 4u;
    wr32(sp, r3);
    r5 = rd32(sp + 0x1cu);
    r4 = rd32(sp + 8u);
    t = cu(0x8c07f408u, sp, r4, r5, r6, r7, fr4);
    sp = sp + 8u;
    if (t == 0u) {
        goto L_ed48;
    }

    /* 8c07ed10 */
    r4 = r12;
    fr7 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = rd32(sp + 4u);
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 0xcu;
    r3 = 0x8c0612ccu;
    fr6 = rdf32(r4);
    r5 = r6;
    r5 = r5 + 8u;
    fr5 = -fr5;
    fr4 = fr6;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    fr7 = -fr7;
    wrf32(r6, fr7);
    r5 = rd32(sp + 4u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 8u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0x18u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    goto L_ee7a;

L_ed48:
    r12 = rd32(sp + 8u);
    r12 = r12 + 0x18u;
    sp = sp - 4u;
    wr32(sp, r12);
    r3 = rd32(sp + 0x20u);
    sp = sp - 4u;
    wr32(sp, r3);
    r5 = rd32(sp + 0x1cu);
    r6 = rd32(sp + 0x14u);
    r7 = rd32(sp + 0x20u);
    r4 = rd32(sp + 8u);
    t = cu(0x8c07f408u, sp, r4, r5, r6, r7, fr4);
    sp = sp + 8u;
    if (t == 0u) {
        goto L_ed9a;
    }

    /* 8c07ed62 */
    r4 = r12;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = rd32(sp + 4u);
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 0xcu;
    r3 = 0x8c0612ccu;
    fr7 = rdf32(r4);
    r5 = r6;
    r5 = r5 + 8u;
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    fr6 = -fr6;
    wrf32(r6, fr6);
    r5 = rd32(sp + 4u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 8u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0x18u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    goto L_ee7a;

L_ed9a:
    r12 = rd32(sp + 8u);
    r6 = r9;
    r10 = rd32(sp + 0xcu);
    r12 = r12 + 0x24u;
    sp = sp - 4u;
    wr32(sp, r12);
    r10 = r10 + 0x48u;
    r3 = rd32(sp + 0x20u);
    r7 = r10;
    sp = sp - 4u;
    wr32(sp, r3);
    r5 = rd32(sp + 0x20u);
    r4 = rd32(sp + 8u);
    t = cu(0x8c07f408u, sp, r4, r5, r6, r7, fr4);
    sp = sp + 8u;
    if (t == 0u) {
        goto L_ee04;
    }

    /* 8c07edb8 */
    r4 = r12;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = rd32(sp + 4u);
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 0xcu;
    r3 = 0x8c0612ccu;
    fr7 = rdf32(r4);
    r5 = r6;
    r5 = r5 + 8u;
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    fr6 = -fr6;
    wrf32(r6, fr6);
    r5 = rd32(sp + 4u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = rd32(sp + 8u);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0x1cu);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    goto L_ee7a;

L_ee04:
    r12 = rd32(sp + 8u);
    r6 = r11;
    r5 = r8;
    r7 = r10;
    r12 = r12 + 0x30u;
    sp = sp - 4u;
    wr32(sp, r12);
    sp = sp - 4u;
    wr32(sp, r9);
    r4 = rd32(sp + 8u);
    t = cu(0x8c07f408u, sp, r4, r5, r6, r7, fr4);
    sp = sp + 8u;
    if (t == 0u) {
        goto L_ee40;
    }

    /* 8c07ee1c */
    r13 = rd32(sp + 4u);
    r5 = r12;
    r4 = r13;
    r4 = r4 + 0xcu;
    (void)cu(0x8c07e448u, sp, r4, r5, r6, r7, fr4);
    r5 = r13;
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    r5 = r13;
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = r5 + 0xcu;
    r4 = r8;
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    goto L_ee7a;

L_ee40:
    r12 = rd32(sp + 8u);
    r6 = r10;
    r7 = r11;
    r12 = r12 + 0x3cu;
    sp = sp - 4u;
    wr32(sp, r12);
    r3 = rd32(sp + 0x18u);
    sp = sp - 4u;
    wr32(sp, r3);
    r5 = rd32(sp + 0x24u);
    r4 = rd32(sp + 8u);
    t = cu(0x8c07f408u, sp, r4, r5, r6, r7, fr4);
    sp = sp + 8u;
    if (t == 0u) {
        goto L_ee88;
    }

    /* 8c07ee5a */
    r13 = rd32(sp + 4u);
    r5 = r12;
    r4 = r13;
    r4 = r4 + 0xcu;
    (void)cu(0x8c07e448u, sp, r4, r5, r6, r7, fr4);
    r5 = r13;
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);
    r5 = r13;
    sp = sp - 4u;
    wrf32(sp, fr0);
    r5 = r5 + 0xcu;
    r4 = rd32(sp + 0x20u);
    fr0 = cf(0x8c0612ccu, sp, r4, r5, r6, r7, fr4);

L_ee7a:
    fr3 = rdf32(sp);
    sp = sp + 4u;
    fr3 = fr3 - fr0;
    wrf32(sp + 0x2cu, fr3);
    goto L_f132;

L_ee88:
    r6 = rd32(sp + 0xcu);
    r7 = r8;
    r5 = rd32(sp + 0u);
    r4 = rd32(sp + 4u);
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = rd32(sp + 4u);
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    r4 = sp;
    r6 = r8;
    wrf32(sp + 0x10u, fr0);
    r5 = rd32(sp + 0u);
    r7 = r9;
    r4 = sp + 0x30u;
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07eed4 */
    r5 = rd32(sp + 0u);
    r4 = sp;
    r7 = rd32(sp + 0x18u);
    r6 = r9;
    r4 = sp + 0x30u;
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07ef08 */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = rd32(sp + 0x18u);
    r7 = rd32(sp + 0xcu);
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    r7 = r11;
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07ef3e */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = rd32(sp + 0x14u);
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    r7 = r10;
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07ef72 */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = r11;
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07efa4 */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r7 = rd32(sp + 0x1cu);
    r6 = r10;
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07efd8 */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = rd32(sp + 0x1cu);
    r7 = rd32(sp + 0x14u);
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07f00c */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = rd32(sp + 0x14u);
    r7 = rd32(sp + 0xcu);
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07f040 */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = rd32(sp + 0x18u);
    r7 = rd32(sp + 0x1cu);
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    r7 = r10;
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07f076 */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = r9;
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    r7 = r11;
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07f0aa */
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    r6 = r8;
    (void)cu(0x8c07f5c0u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    r4 = sp + 0x30u;
    fr0 = cf(0x8c061378u, sp, r4, r5, r6, r7, fr4);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x10u);
    if (fr3 > fr4) {
        cpy(sp, fr4);
    }

    /* 8c07f0dc */
    fr3 = rdf32(sp + 0x10u);
    fr3 = sh4_fsrra(fr3);
    wrf32(sp + 0x28u, fr3);
    fr2 = rdf32(sp + 0x10u);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x10u, fr2);
    r13 = rd32(sp + 4u);
    r6 = rd32(sp + 0u);
    r4 = r13 + 0xcu;
    r5 = r13;
    (void)cu(0x8c07e47cu, sp, r4, r5, r6, r7, fr4);
    r5 = r13;
    fr4 = rdf32(sp + 0x28u);
    r4 = r13;
    r5 = r13 + 0xcu;
    r4 = r13 + 0xcu;
    (void)cu(0x8c07e462u, sp, r4, r5, r6, r7, fr4);
    r5 = rd32(sp + 0u);
    fr3 = rdf32(sp + 0x10u);
    fr2 = rdf32(sp + 0x24u);
    fr1 = rdf32(0x8c07f178u);
    r6 = r13;
    fr2 = fr2 + fr3;
    r6 = r6 + 0xcu;
    fr4 = fr2;
    fr4 = fr4 * fr1;
    (void)cu(0x8c07e49cu, sp, r13, r5, r6, r7, fr4);
    fr3 = rdf32(sp + 0x10u);
    fr2 = rdf32(sp + 0x24u);
    fr2 = fr2 - fr3;
    goto L_15a;

L_f132:
    r13 = rd32(sp + 4u);
    fr3 = rdf32(sp + 0x2cu);
    fr2 = rdf32(sp + 0x24u);
    fr1 = rdf32(0x8c07f178u);
    r6 = r13;
    fr2 = fr2 - fr3;
    r5 = rd32(sp + 0u);
    r6 = r6 + 0xcu;
    fr4 = fr2;
    fr4 = fr4 * fr1;
    (void)cu(0x8c07e49cu, sp, r13, r5, r6, r7, fr4);
    fr3 = rdf32(sp + 0x2cu);
    fr2 = rdf32(sp + 0x24u);
    fr2 = fr2 + fr3;

L_15a:
    wrf32(r13 + 0x18u, fr2);
    return;
}
