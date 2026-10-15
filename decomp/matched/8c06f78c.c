#include "tc_rt.h"

/* Call helper: r4..r7 and fr4 are the argument registers, sp is the r15 value at the call. */
static u32 call_int(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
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

void fn_8c06f78c(u32 param_2, u32 param_3)
{
    u32 F;
    u32 P;
    u32 Q;
    u32 flags;
    u32 v;
    u32 w;
    u32 ret;
    u32 a4;
    u32 a5;
    u32 a6;
    u32 a7;
    u32 i;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    /* r15 after prologue and frame allocation: 0x8cffe000 - 28 - 1572 */
    F = 0x8cffd9c0u;
    P = param_2;
    Q = param_3;

    wr32(F, P);
    wr32(F + 4u, Q);

    if ((rd32(P) & 0x10u) == 0u) {
        goto L_f7e4;
    }

    /* flags & 0x10 set */
    (void)call_int(0x8c0622f6u, F, P + 4u, 0u, 0u, 0u, 1.0f);
    wrf32(P + 0x28u, 0.0f);
    wrf32(P + 0x30u, 0.0f);
    wrf32(P + 0x2cu, 0.0f);
    wr32(P + 0x4cu, Q);
    wrf32(P + 0x34u, 0.0f);
    return;

L_f7e4:
    (void)call_int(0x8c0622f6u, F, F + 0x5f4u, 0u, 0u, 0u, 1.0f);
    wrf32(F + 0x618u, 0.0f);
    wrf32(F + 0x620u, 0.0f);
    wrf32(F + 0x61cu, 0.0f);
    flags = rd32(P) & 0xfffffff9u;
    wr32(P, flags);
    v = rd32(F + 4u) - rd32(P + 0x4cu);
    fr3 = (f32)(s32)v;
    if ((s32)v < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    w = rd32(P + 0x58u);
    fr2 = (f32)(s32)w;
    if ((s32)w < 0) {
        fr2 = fr2 + 4294967296.0f;
    }
    fr3 = fr3 / fr2;
    fr2 = 1.0f;
    wrf32(F + 8u, fr3);
    if (fr3 > fr2) {
        goto L_f844;
    }
    goto L_fb1c;

L_f844:
    v = rd32(F + 4u) - rd32(P + 0x4cu);
    fr2 = 0.0f;
    fr3 = (f32)(s32)v;
    fr4 = fr3;
    if (fr2 > fr3) {
        fr3 = fr4 + 4294967296.0f;
    } else {
        fr3 = fr4;
    }
    wrf32(F + 0xcu, fr3);
    fr2 = 1.0f;
    fr3 = rdf32(P + 0x34u);
    fr3 = -fr3;
    fr4 = fr3;
    fr4 = fr4 + fr2;

L_f884:
    a5 = rd32(P + 0x48u) + 8u;
    (void)call_int(0x8c06f6deu, F, F + 0x5f4u, a5, 0u, 0u, fr4);
    flags = rd32(P);
    if ((flags & 1u) == 0u) {
        goto L_f8d8;
    }
    v = (flags | 2u) & 0xfffffffeu;
    wr32(P, v);
    if ((v & 8u) == 0u) {
        goto L_f8d8;
    }
    wr32(P, rd32(P) | 0x10u);
    wr32(P, rd32(P) & 0xfffffff7u);
    goto L_faa4;

L_f8d8:
    w = rd32(P + 0x58u);
    fr3 = (f32)(s32)w;
    if ((s32)w < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    fr2 = rdf32(F + 0xcu);
    fr2 = fr2 - fr3;
    wrf32(F + 0xcu, fr2);
    v = rd32(P + 0x40u);
    w = rd32(P + 0x48u);
    wr32(P + 0x40u, w);
    wr32(P + 0x48u, v);
    if (rd32(P + 0x930u) != 0u) {
        goto L_f978;
    }

    /* [P+0x930] == 0 */
    wr32(F - 4u, P);
    ret = call_int(0x8c05034cu, F - 4u, rd32(P + 0x5cu), rd32(P + 0x50u), 0u, 0u, 0.0f);
    wr32(P, rd32(P) | ret);
    v = rd32(P + 0x54u);
    wr32(P + 0x50u, v);
    wr32(F - 4u, P + 0x54u);
    ret = call_int(0x8c0500eau, F - 4u, rd32(P + 0x5cu), rd32(P + 0x54u), rd32(P + 0x48u), 0u, 0.0f);
    wr32(P + 0x54u, ret);
    w = rd32(P + 0x48u);
    wr32(P + 0x58u, rd32(w));
    v = rd32(P + 0x48u);
    wr32(P, rd32(P) | rd32(v + 4u));
    goto L_fa80;

L_f978:
    wr32(F - 4u, P);
    ret = call_int(0x8c05034cu, F - 4u, rd32(P + 0x5cu), rd32(P + 0x50u), 0u, 0u, 0.0f);
    wr32(P, rd32(P) | ret);
    wr32(F - 4u, P);
    ret = call_int(0x8c05034cu, F - 4u, rd32(P + 0x930u), rd32(P + 0x50u), 0u, 0u, 0.0f);
    wr32(P, rd32(P) | ret);
    ret = call_int(0x8c0500eau, F, rd32(P + 0x5cu), rd32(P + 0x54u), F + 0x304u, 0u, 0.0f);
    wr32(F + 0x10u, ret);
    ret = call_int(0x8c0500eau, F, rd32(P + 0x930u), rd32(P + 0x54u), F + 0x14u, 0u, 0.0f);
    wr32(P + 0x50u, rd32(P + 0x54u));
    wr32(P + 0x54u, rd32(F + 0x10u));
    fr5 = rdf32(P + 0x934u);
    w = rd32(F + 0x304u);
    fr3 = (f32)(s32)w;
    if ((s32)w < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    fr2 = fr5;
    v = rd32(F + 0x14u);
    fr0 = 1.0f;
    fr2 = -fr2;
    fr2 = fr2 + fr0;
    fr1 = (f32)(s32)v;
    if ((s32)v < 0) {
        fr1 = fr1 + 4294967296.0f;
    }
    fr2 = fr2 * fr1;
    fr0 = fr3;
    fr3 = 2147483648.0f;
    fr2 = fr0 * fr5 + fr2;
    fr4 = fr2;
    if (fr2 > fr3) {
        fr3 = fr4 + (-4294967296.0f);
    } else {
        fr3 = fr4;
    }
    w = (u32)sh4_ftrc(fr3);
    wr32(P + 0x58u, w);
    fr4 = rdf32(P + 0x934u);
    a5 = rd32(P + 0x48u) + 8u;
    a4 = rd32(P + 0x5cu);
    a6 = F + 0x30cu;
    a7 = F + 0x1cu;
    (void)call_int(0x8c0510ceu, F, rd32(a4), a5, a6, a7, fr4);
    v = rd32(F + 0x308u);
    wr32(P, rd32(P) | v);

L_fa80:
    fr4 = 1.0f;
    w = rd32(P + 0x58u);
    fr3 = (f32)(s32)w;
    if ((s32)w < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    fr2 = rdf32(F + 0xcu);
    if (fr2 > fr3) {
        goto L_f884;
    }

L_faa4:
    wr32(P, rd32(P) | 4u);
    flags = rd32(P);
    if ((flags & 0x10u) == 0u) {
        goto L_facc;
    }
    wr32(P + 0x4cu, Q);
    wrf32(F + 8u, 1.0f);
    wrf32(P + 0x34u, 1.0f);
    wr32(P + 0x58u, 1u);
    goto L_fb1c;

L_facc:
    w = rd32(P + 0x58u);
    fr2 = 0.0f;
    fr3 = (f32)(s32)w;
    fr5 = fr3;
    if (fr2 > fr3) {
        fr4 = fr5 + 4294967296.0f;
    } else {
        fr4 = fr5;
    }
    fr3 = rdf32(F + 0xcu);
    fr3 = fr3 / fr4;
    fr2 = 2147483648.0f;
    fr4 = fr4 * fr3;
    wrf32(F + 8u, fr3);
    if (fr2 > fr4) {
        goto L_fb06;
    }
    fr2 = fr2 + fr2;
    fr4 = fr4 - fr2;

L_fb06:
    w = (u32)sh4_ftrc(fr4);
    v = rd32(F + 4u);
    fr3 = 0.0f;
    wr32(P + 0x4cu, v - w);
    wrf32(P + 0x34u, fr3);

L_fb1c:
    fr4 = rdf32(F + 8u);
    w = rd32(P + 0x5cu);
    a5 = rd32(P + 0x44u) + 8u;
    a6 = rd32(P + 0x40u) + 8u;
    a7 = rd32(P + 0x48u) + 8u;
    (void)call_int(0x8c051084u, F, rd32(w), a5, a6, a7, fr4);
    fr3 = rdf32(P + 0x34u);
    fr4 = rdf32(F + 8u);
    fr4 = fr4 - fr3;
    a5 = rd32(P + 0x48u) + 8u;
    (void)call_int(0x8c06f6deu, F, F + 0x5f4u, a5, 0u, 0u, fr4);
    a4 = F + 0x5f4u;
    for (i = 0u; i < 12u; i++) {
        wr32(P + 4u + 4u * i, rd32(a4 + 4u * i));
    }
    fr3 = rdf32(F + 8u);
    wrf32(P + 0x34u, fr3);
    return;
}
