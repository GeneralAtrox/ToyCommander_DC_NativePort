#include "tc_rt.h"

/* Call a callee that returns r0; fr4 is the first float argument (0 when the callee takes none). */
static u32 call_u(u32 target, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    for (i = 1; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return tc_call(target, &a);
}

/* Call a callee that returns fr0. */
static f32 call_f(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return tc_callf(target, &a);
}

u32 fn_8c092d58(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_6, u32 param_7, f32 param_fr4)
{
    /* r15 after the prologue: 0x8cffe000 - 0x5c */
    u32 F = 0x8cffdfa4u;
    u32 r11 = param_r7;
    u32 r6;
    u32 r7;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 c;

    wr32(F + 0x14, param_r4);
    wr32(F + 0x10, param_r5);
    wr32(F + 0xc, param_r6);
    wrf32(F + 0x8, param_fr4);

    r7 = F + 0x40;
    r6 = F + 0x48;
    fr6 = rdf32(param_6);
    fr9 = rdf32(param_7);
    fr7 = rdf32(param_6 + 4);
    fr8 = rdf32(param_7 + 4);
    fr9 = fr9 - fr6;
    fr4 = rdf32(param_6 + 8);
    fr5 = rdf32(param_7 + 8);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 = r6 - 4;
    wrf32(r6, fr8);
    wrf32(r7, fr9);
    (void)call_u(0x8c0612f4u, F + 0x40, F + 0x40, r6, r7, 0.0f);

    fr0 = call_f(0x8c0612cc, F + 0x40, r11, r6, r7);
    fr0 = (fr0 < 0.0f) ? -fr0 : fr0;
    c = rdf32(0x8c092e40u);
    if (fr0 > c) {
        return 0;
    }

    (void)call_u(0x8c092536u, F + 0x34, F + 0x40, r11, F + 0x40, 0.0f);
    (void)call_u(0x8c092536u, F + 0x28, F + 0x40, F + 0x34, F + 0x40, 0.0f);
    (void)call_u(0x8c0612f4u, F + 0x28, F + 0x28, F + 0x34, F + 0x40, 0.0f);

    fr0 = call_f(0x8c0612cc, F + 0x28, r11, F + 0x34, F + 0x40);
    wrf32(F + 0x18, fr0);

    {
        u32 a6 = param_6;
        u32 a5 = rd32(F + 0xc);
        (void)call_u(0x8c0924f4u, F + 0x1c, a5, a6, F + 0x40, 0.0f);
    }

    fr0 = call_f(0x8c0612cc, F + 0x1c, r11, param_6, F + 0x40);

    fr4 = fr0;
    fr3 = rdf32(F + 0x18);
    fr4 = fr4 / fr3;
    wrf32(F + 0x0, fr4);
    fr3 = rdf32(F + 0x8);
    fr2 = fr4;
    fr4 = fr4 * fr2;
    fr2 = fr3;
    fr2 = fr2 * fr3;
    fr2 = fr2 - fr4;
    wrf32(F + 0x4, fr2);
    fr1 = rdf32(0x8c092e44u);
    fr2 = (fr2 < 0.0f) ? -fr2 : fr2;
    fr3 = 0.0f;
    if (fr1 > fr2) {
        wrf32(F + 0x4, 0.0f);
    }
    fr2 = rdf32(F + 0x4);
    if (fr3 > fr2) {
        return 0;
    }

    /* 8c092e50 */
    fr0 = call_f(0x8c0612e4, F + 0x34, 0, 0, 0);
    fr3 = rdf32(F + 0x4);
    fr3 = fr3 / fr0;
    fr3 = sh4_fsqrt_rm(fr3);
    fr4 = fr3;
    (void)call_u(0x8c09249cu, F + 0x34, F + 0x34, 0, 0, fr4);

    fr4 = rdf32(F + 0x0);
    (void)call_u(0x8c092514u, F + 0x28, param_6, F + 0x28, 0, fr4);

    {
        u32 a4 = rd32(F + 0x14);
        (void)call_u(0x8c0924b6u, a4, F + 0x28, F + 0x34, 0, 0.0f);
    }
    {
        u32 a4 = rd32(F + 0x10);
        (void)call_u(0x8c0924f4u, a4, F + 0x28, F + 0x34, 0, 0.0f);
    }

    return 1;
}
