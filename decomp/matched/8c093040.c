#include "tc_rt.h"

static void fill(TcArgs *a, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, f32 f5)
{
    u32 i;
    a->r[0] = a4;
    a->r[1] = a5;
    a->r[2] = a6;
    a->r[3] = a7;
    a->fr[0] = f4;
    a->fr[1] = f5;
    for (i = 2; i < 8; i++) {
        a->fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        a->rlo[i] = 0;
    }
}

static u32 ci(u32 t, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, f32 f5)
{
    TcArgs a;
    fill(&a, sp, a4, a5, a6, a7, f4, f5);
    return tc_call(t, &a);
}

static f32 cf(u32 t, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, f32 f5)
{
    TcArgs a;
    fill(&a, sp, a4, a5, a6, a7, f4, f5);
    return tc_callf(t, &a);
}

static u32 pu(u32 sp, u32 v)
{
    wr32(sp - 4u, v);
    return sp - 4u;
}

static u32 pf(u32 sp, f32 v)
{
    wrf32(sp - 4u, v);
    return sp - 4u;
}

static u32 lb(u32 a)
{
    return (u32)(s32)(s8)rd8(a);
}

static void cp12(u32 dst, u32 src)
{
    wr32(dst, rd32(src));
    wr32(dst + 4u, rd32(src + 4u));
    wr32(dst + 8u, rd32(src + 8u));
}

void fn_8c093040(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s0, u32 param_s1, f32 param_fr4, f32 param_fr5)
{
    u32 sp = 0x8cffdf18u;
    u32 r1 = 0, r2 = 0, r3 = 0, r8 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 p = 0, b0 = 0, b1 = 0, b2 = 0, b3 = 0, t = 0, rv = 0;
    f32 f0 = 0.0f, fa = 0.0f, fb = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fk = 0.0f;

    wr32(sp + 0x34u, param_r4);
    wr32(sp + 0x10u, param_r5);
    wr32(sp + 4u, param_r6);
    wr32(sp + 8u, param_r7);
    wrf32(sp + 0x24u, param_fr4);
    wrf32(sp + 0x20u, param_fr5);
    r11 = param_s0;
    r10 = param_s1;
    r13 = param_r6 + 12u * param_r7;

    fr3 = rdf32(0x8c0a0ee4u);
    wrf32(sp, fr3);
    ci(0x8c0924f4u, sp, 0xc0u + sp, r10, r11, 0, 0.0f, 0.0f);
    ci(0x8c0612f4u, sp, sp + 0xc0u, sp + 0xc0u, 0, 0, 0.0f, 0.0f);
    ci(0x8c092536u, sp, sp + 0xb4u, sp + 0xc0u, r13, 0, 0.0f, 0.0f);
    f0 = cf(0x8c0612e4u, sp, sp + 0xb4u, 0, 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(0x8c093148u);
    if (!(f0 > fr3)) {
        goto L_314c;
    }
    ci(0x8c092536u, sp, sp + 0xa8u, sp + 0xc0u, sp + 0xb4u, 0, 0.0f, 0.0f);
    ci(0x8c0612f4u, sp, sp + 0xa8u, sp + 0xa8u, 0, 0, 0.0f, 0.0f);
    fr4 = rdf32(sp + 0x24u);
    ci(0x8c09249cu, sp, sp + 0x90u, sp + 0xa8u, 0, 0, fr4, 0.0f);
    fr4 = rdf32(sp + 0x20u);
    ci(0x8c09249cu, sp, sp + 0x84u, sp + 0xa8u, 0, 0, fr4, 0.0f);
    f0 = cf(0x8c0612ccu, sp, sp + 0xa8u, r13, 0, 0, 0.0f, 0.0f);
    if (!(0.0f > f0)) {
        goto L_310a;
    }
    ci(0x8c0924d6u, sp, sp + 0x90u, r11, 0, 0, 0.0f, 0.0f);
    ci(0x8c0924d6u, sp, sp + 0x84u, r10, 0, 0, 0.0f, 0.0f);
    goto L_316c;

L_310a:
    ci(0x8c0924f4u, sp, sp + 0x90u, r11, sp + 0x90u, 0, 0.0f, 0.0f);
    ci(0x8c0924f4u, sp, sp + 0x84u, r10, sp + 0x84u, 0, 0.0f, 0.0f);
    goto L_316c;

L_314c:
    cp12(sp + 0x90u, r11);
    cp12(sp + 0x84u, r10);

L_316c:
    fa = cf(0x8c0612ccu, sp, sp + 0x90u, r13, 0, 0, 0.0f, 0.0f);
    sp = pf(sp, fa);
    fb = cf(0x8c0612ccu, sp, sp + 0x88u, r13, 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp);
    sp = sp + 4u;
    if (!(fr3 > fb)) {
        goto L_3198;
    }
    cp12(sp + 0x90u, sp + 0x84u);

L_3198:
    r1 = rd32(sp + 8u);
    r1 = r1 << 2;
    wr32(sp + 0x28u, r1);
    p = r1 + 0x8c0ad6ecu;
    b0 = lb(p);
    p = p + 1u;
    r1 = rd32(sp + 0x10u);
    r12 = r1 + 12u * b0;
    b1 = lb(p);
    p = p + 1u;
    wr32(sp + 0x18u, r1 + 12u * b1);
    b2 = lb(p);
    p = p + 1u;
    wr32(sp + 0x1cu, rd32(sp + 0x10u) + 12u * b2);
    b3 = lb(p);
    wr32(sp + 0x14u, rd32(sp + 0x10u) + 12u * b3);

    p = rd32(sp + 0x28u) + 0x8c0ad6d4u;
    r2 = rd32(sp + 4u);
    b0 = lb(p);
    p = p + 1u;
    r8 = r2 + 12u * b0;
    b1 = lb(p);
    p = p + 1u;
    wr32(sp + 8u, r2 + 12u * b1);
    b2 = lb(p);
    p = p + 1u;
    wr32(sp + 0xcu, r2 + 12u * b2);
    b3 = lb(p);
    wr32(sp + 4u, r2 + 12u * b3);

    fa = cf(0x8c0612ccu, sp, r12, r8, 0, 0, 0.0f, 0.0f);
    wrf32(sp + 0x44u, fa);
    fa = cf(0x8c0612ccu, sp, rd32(sp + 0x18u), rd32(sp + 8u), 0, 0, 0.0f, 0.0f);
    wrf32(sp + 0x38u, fa);
    fa = cf(0x8c0612ccu, sp, rd32(sp + 0x1cu), rd32(sp + 0xcu), 0, 0, 0.0f, 0.0f);
    wrf32(sp + 0x3cu, fa);
    fa = cf(0x8c0612ccu, sp, rd32(sp + 0x14u), rd32(sp + 4u), 0, 0, 0.0f, 0.0f);
    wrf32(sp + 0x40u, fa);
    fb = cf(0x8c0612ccu, sp, sp + 0x90u, r8, 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x44u);
    fk = rdf32(0x8c0932ecu);
    if ((fb - fr3) > fk) {
        goto L_32aa;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x90u, rd32(sp + 8u), 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x38u);
    if ((fa - fr3) > fk) {
        goto L_32aa;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x90u, rd32(sp + 0xcu), 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x3cu);
    if ((fa - fr3) > fk) {
        goto L_32aa;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x90u, rd32(sp + 4u), 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x40u);
    if ((fa - fr3) > fk) {
        goto L_32aa;
    }
    goto L_3486;

L_32aa:
    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0xcu);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x20u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x1cu);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x30u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x20u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x34u);
    sp = pu(sp, r3);
    sp = pu(sp, r8);
    fr4 = rdf32(sp + 0x48u);
    ci(0x8c092f58u, sp, 0xc0u + sp, sp + 0x24u, r13, r12, fr4, 0.0f);

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    sp = pu(sp, r8);
    sp = pu(sp, r12);
    r2 = rd32(sp + 0x38u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x4cu);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x48u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x5cu);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x4cu);
    sp = pu(sp, r2);
    fr4 = rdf32(sp + 0x6cu);
    ci(0x8c092f58u, sp, 0xe4u + sp, sp + 0x48u, r13, rd32(sp + 0x60u), fr4, 0.0f);

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0x58u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x6cu);
    sp = pu(sp, r3);
    sp = pu(sp, r8);
    sp = pu(sp, r12);
    r3 = rd32(sp + 0x64u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x78u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x74u);
    sp = pu(sp, r3);
    fr4 = rdf32(sp + 0x90u);
    ci(0x8c092f58u, sp, 0x108u + sp, sp + 0x6cu, r13, rd32(sp + 0x88u), fr4, 0.0f);
    sp = sp + 0x6cu;

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0x14u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x28u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x18u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x2cu);
    sp = pu(sp, r3);
    sp = pu(sp, r8);
    sp = pu(sp, r12);
    r3 = rd32(sp + 0x24u);
    sp = pu(sp, r3);
    fr4 = rdf32(sp + 0x48u);
    ci(0x8c092f58u, sp, 0xc0u + sp, sp + 0x24u, r13, rd32(sp + 0x38u), fr4, 0.0f);

    sp = pu(sp, r11);
    sp = pu(sp, r10);
    r2 = rd32(sp + 0x30u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x44u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x40u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x54u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x44u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x58u);
    sp = pu(sp, r3);
    sp = pu(sp, r8);
    fr4 = rdf32(sp + 0x68u);
    ci(0x8c092f58u, sp, 0xe4u + sp, sp + 0x48u, r13, r12, fr4, 0.0f);

    sp = pu(sp, r11);
    sp = pu(sp, r10);
    sp = pu(sp, r8);
    sp = pu(sp, r12);
    r2 = rd32(sp + 0x5cu);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x70u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x6cu);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x80u);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x70u);
    sp = pu(sp, r2);
    fr4 = rdf32(sp + 0x8cu);
    ci(0x8c092f58u, sp, 0x108u + sp, sp + 0x6cu, r13, rd32(sp + 0x84u), fr4, 0.0f);
    sp = sp + 0x6cu;

    sp = pu(sp, r11);
    sp = pu(sp, r10);
    r2 = rd32(sp + 0x10u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x24u);
    sp = pu(sp, r3);
    sp = pu(sp, r8);
    sp = pu(sp, r12);
    r3 = rd32(sp + 0x1cu);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x30u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x2cu);
    sp = pu(sp, r3);
    fr4 = rdf32(sp + 0x44u);
    ci(0x8c092f58u, sp, 0xc0u + sp, sp + 0x24u, r13, rd32(sp + 0x40u), fr4, 0.0f);

    sp = pu(sp, r11);
    sp = pu(sp, r10);
    r2 = rd32(sp + 0x38u);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x4cu);
    sp = pu(sp, r3);
    r2 = rd32(sp + 0x3cu);
    sp = pu(sp, r2);
    r3 = rd32(sp + 0x50u);
    sp = pu(sp, r3);
    sp = pu(sp, r8);
    sp = pu(sp, r12);
    r3 = rd32(sp + 0x48u);
    sp = pu(sp, r3);
    fr4 = rdf32(sp + 0x68u);
    ci(0x8c092f58u, sp, 0xe4u + sp, sp + 0x48u, r13, rd32(sp + 0x5cu), fr4, 0.0f);
    sp = sp + 0x48u;
    goto L_34ae;

L_3486:
    cp12(sp + 0x9cu, sp + 0x90u);
    rv = ci(0x8c0924f4u, sp, sp + 0xa8u, sp + 0x90u, r12, 0, 0.0f, 0.0f);
    fa = cf(0x8c0612ccu, sp, rv, r13, 0, 0, 0.0f, 0.0f);
    wrf32(sp, fa);

L_34ae:
    fr2 = rdf32(sp);
    fr3 = rdf32(0x8c093618u);
    if (fr2 > fr3) {
        goto L_351c;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x9cu, r8, 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x44u);
    fk = rdf32(0x8c093618u);
    if ((fa - fr3) > fk) {
        goto L_351c;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x9cu, rd32(sp + 8u), 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x38u);
    if ((fa - fr3) > fk) {
        goto L_351c;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x9cu, rd32(sp + 0xcu), 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x3cu);
    if ((fa - fr3) > fk) {
        goto L_351c;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x9cu, rd32(sp + 4u), 0, 0, 0.0f, 0.0f);
    fr3 = rdf32(sp + 0x40u);
    if ((fa - fr3) > fk) {
        goto L_351c;
    }
    goto L_3868;

L_351c:
    fa = cf(0x8c0612ccu, sp, r12, r13, 0, 0, 0.0f, 0.0f);
    wrf32(sp + 0x30u, fa);
    wr32(sp + 0x2cu, rd32(sp + 0x28u) + 0x8c0ad6ecu);
    wr32(sp + 0x28u, rd32(sp + 0x28u) + 0x8c0ad704u);

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0x30u);
    wr32(sp + 0x30u, r2 + 1u);
    r1 = rd32(sp + 0x18u);
    sp = pu(sp, r1 + 12u * lb(r2));
    r2 = rd32(sp + 0x38u);
    wr32(sp + 0x38u, r2 + 1u);
    sp = pu(sp, r1 + 12u * lb(r2));
    fr5 = rdf32(sp + 0x30u);
    fr4 = rdf32(sp + 0x34u);
    ci(0x8c09256cu, sp, sp + 0xacu, sp + 0x10u, r12, r13, fr4, fr5);

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0x40u);
    wr32(sp + 0x40u, r2 + 1u);
    r1 = rd32(sp + 0x28u);
    sp = pu(sp, r1 + 12u * lb(r2));
    r2 = rd32(sp + 0x48u);
    wr32(sp + 0x48u, r2 + 1u);
    sp = pu(sp, r1 + 12u * lb(r2));
    fr5 = rdf32(sp + 0x40u);
    fr4 = rdf32(sp + 0x44u);
    ci(0x8c09256cu, sp, sp + 0xbcu, sp + 0x20u, r12, r13, fr4, fr5);

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0x50u);
    wr32(sp + 0x50u, r2 + 1u);
    r1 = rd32(sp + 0x38u);
    sp = pu(sp, r1 + 12u * lb(r2));
    r2 = rd32(sp + 0x58u);
    wr32(sp + 0x58u, r2 + 1u);
    sp = pu(sp, r1 + 12u * lb(r2));
    fr5 = rdf32(sp + 0x50u);
    fr4 = rdf32(sp + 0x54u);
    ci(0x8c09256cu, sp, sp + 0xccu, sp + 0x30u, r12, r13, fr4, fr5);

    sp = pu(sp, r10);
    sp = pu(sp, r11);
    r2 = rd32(sp + 0x60u);
    r1 = rd32(sp + 0x48u);
    sp = pu(sp, r1 + 12u * lb(r2));
    r2 = rd32(sp + 0x68u);
    sp = pu(sp, r1 + 12u * lb(r2));
    fr5 = rdf32(sp + 0x60u);
    fr4 = rdf32(sp + 0x64u);
    ci(0x8c09256cu, sp, sp + 0xdcu, sp + 0x40u, r12, r13, fr4, fr5);
    sp = sp + 0x40u;

    rv = ci(0x8c092536u, sp, sp + 0xa8u, sp + 0xb4u, sp + 0xc0u, 0, 0.0f, 0.0f);
    ci(0x8c0612f4u, sp, sp + 0x78u, rv, 0, 0, 0.0f, 0.0f);
    fr4 = rdf32(sp + 0x24u);
    ci(0x8c09249cu, sp, sp + 0xa8u, sp + 0x78u, 0, 0, fr4, 0.0f);
    ci(0x8c0924b6u, sp, sp + 0x6cu, r11, sp + 0xa8u, 0, 0.0f, 0.0f);
    ci(0x8c0924f4u, sp, sp + 0x48u, r11, sp + 0xa8u, 0, 0.0f, 0.0f);
    fr4 = rdf32(sp + 0x20u);
    ci(0x8c09249cu, sp, sp + 0xa8u, sp + 0x78u, 0, 0, fr4, 0.0f);
    ci(0x8c0924b6u, sp, sp + 0x60u, r10, sp + 0xa8u, 0, 0.0f, 0.0f);
    ci(0x8c0924f4u, sp, sp + 0x54u, r10, sp + 0xa8u, 0, 0.0f, 0.0f);

    t = ci(0x8c092ea0u, sp, sp + 0x6cu, sp + 0x60u, r12, r8, 0.0f, 0.0f);
    if (t != 0) {
        goto L_37c8;
    }
    t = ci(0x8c092ea0u, sp, sp + 0x6cu, sp + 0x60u, rd32(sp + 0x18u), rd32(sp + 8u), 0.0f, 0.0f);
    if (t != 0) {
        goto L_37c8;
    }
    t = ci(0x8c092ea0u, sp, sp + 0x6cu, sp + 0x60u, rd32(sp + 0x1cu), rd32(sp + 0xcu), 0.0f, 0.0f);
    if (t != 0) {
        goto L_37c8;
    }
    t = ci(0x8c092ea0u, sp, sp + 0x6cu, sp + 0x60u, rd32(sp + 0x14u), rd32(sp + 4u), 0.0f, 0.0f);
    if (t != 0) {
        goto L_37c8;
    }
    fa = cf(0x8c0612ccu, sp, sp + 0x6cu, r13, 0, 0, 0.0f, 0.0f);
    fr4 = fa;
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp);
    fr4 = fr4 - fr3;
    if (!(fr2 > fr4)) {
        goto L_3776;
    }
    wrf32(sp, fr4);
    cp12(sp + 0x9cu, sp + 0x6cu);

L_3776:
    fb = cf(0x8c0612ccu, sp, sp + 0x60u, r13, 0, 0, 0.0f, 0.0f);
    fr4 = fb;
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp);
    fr4 = fr4 - fr3;
    if (!(fr2 > fr4)) {
        goto L_37c8;
    }
    wrf32(sp, fr4);
    cp12(sp + 0x9cu, sp + 0x60u);

L_37c8:
    t = ci(0x8c092ea0u, sp, sp + 0x54u, sp + 0x48u, r12, r8, 0.0f, 0.0f);
    if (t != 0) {
        goto L_3868;
    }
    t = ci(0x8c092ea0u, sp, sp + 0x54u, sp + 0x48u, rd32(sp + 0x18u), rd32(sp + 8u), 0.0f, 0.0f);
    if (t != 0) {
        goto L_3868;
    }
    t = ci(0x8c092ea0u, sp, sp + 0x54u, sp + 0x48u, rd32(sp + 0x1cu), rd32(sp + 0xcu), 0.0f, 0.0f);
    if (t != 0) {
        goto L_3868;
    }
    t = ci(0x8c092ea0u, sp, sp + 0x54u, sp + 0x48u, rd32(sp + 0x14u), rd32(sp + 4u), 0.0f, 0.0f);
    if (t != 0) {
        goto L_3868;
    }
    fb = cf(0x8c0612ccu, sp, sp + 0x54u, r13, 0, 0, 0.0f, 0.0f);
    fr4 = fb;
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp);
    fr4 = fr4 - fr3;
    if (!(fr2 > fr4)) {
        goto L_383e;
    }
    wrf32(sp, fr4);
    cp12(sp + 0x9cu, sp + 0x54u);

L_383e:
    fa = cf(0x8c0612ccu, sp, sp + 0x48u, r13, 0, 0, 0.0f, 0.0f);
    fr4 = fa;
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp);
    fr4 = fr4 - fr3;
    if (!(fr2 > fr4)) {
        goto L_3868;
    }
    wrf32(sp, fr4);
    cp12(sp + 0x9cu, sp + 0x48u);

L_3868:
    fr2 = rdf32(sp);
    fr3 = 0.0f;
    if (fr3 > fr2) {
        goto L_387a;
    }
    fr1 = 1.0f;
    if (!(fr1 > fr2)) {
        goto L_387a;
    }
    wrf32(sp, 0.0f);

L_387a:
    fr2 = rdf32(sp);
    fr3 = 0.0f;
    if (fr2 > fr3) {
        goto L_38b0;
    }
    r2 = rd32(sp + 0x34u);
    fr1 = rdf32(r2 + 0x18u);
    if (!(fr2 > fr1)) {
        goto L_38b0;
    }
    p = rd32(sp + 0x34u);
    cp12(p, sp + 0x9cu);
    wr32(p + 0xcu, rd32(r13));
    wr32(p + 0x10u, rd32(r13 + 4u));
    wr32(p + 0x14u, rd32(r13 + 8u));
    wrf32(p + 0x18u, rdf32(sp));

L_38b0:
    sp = sp + 0xccu;
    return;
}
