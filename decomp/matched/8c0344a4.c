#include "tc_rt.h"

/* The callee's stack-argument words: @(0,r15)..@(28,r15) at the call. */
static void fill_s(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c0344a4(s32 param_2, s32 param_3, s32 param_4)
{
    /* r15 after mov.l r13,@-r15; mov.l r12,@-r15; sts.l PR,@-r15; add #-0x38,r15:
       0x8cffe000 - 0xc - 0x38 = 0x8cffdfbc. Local frame is sp+0..sp+0x37. */
    u32 sp = 0x8cffdfbcu;
    u32 p = (u32)param_2;
    u32 q = (u32)param_3;
    u32 r3, r4, r5, r6;
    f32 fr0, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };

    if ((u32)param_4 != 0u) {
        /* 8c0345c4 */
        a.r[0] = q + 0x48u;
        a.fr[0] = 0.0f;
        fill_s(&a, sp);
        (void)tc_call(0x8c033eb0u, &a);
        a.r[0] = q + 0x60u;
        a.fr[0] = 0.0f;
        fill_s(&a, sp);
        (void)tc_call(0x8c033eb0u, &a);
        return;
    }

    /* 8c0344b6 */
    r4 = rd32(p + 0x10cu);
    r3 = r4 + 0xd8u;
    fr3 = rdf32(r4 + 0xe4u);
    wr32(sp + 0xcu, r3);
    wrf32(sp, fr3);
    r4 = rd32(sp + 0xcu);
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr6 = fr6 * fr3;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr3;
    fr4 = fr4 * fr3;
    wrf32(q + 0x50u, fr4);
    wrf32(q + 0x4cu, fr5);
    wrf32(q + 0x48u, fr6);
    wrf32(q + 0x60u, 0.0f);
    wrf32(q + 0x68u, 0.0f);
    wrf32(q + 0x64u, 0.0f);

    /* call 8c0612e4(r4 = q+0x54) */
    a.r[0] = q + 0x54u;
    fill_s(&a, sp);
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    fr3 = fr0;
    wrf32(sp + 4u, fr0);
    if (fr3 > fr4) {
        /* 8c03450a */
        fr7 = fr4;
        fr7 = fr7 / fr3;
        r4 = q + 0x54u;
        fr5 = rdf32(r4);
        r4 += 4u;
        r6 = q + 0x54u;
        fr6 = rdf32(r4);
        r4 += 4u;
        r5 = r6 + 8u;
        fr4 = rdf32(r4);
        fr4 = fr4 * fr7;
        fr5 = fr5 * fr7;
        fr6 = fr6 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr6);
        wrf32(r6, fr5);
    }

    /* 8c03452c */
    fr3 = 0.0f;
    fr2 = rdf32(sp + 4u);
    if (fr2 > fr3) {
        /* 8c034536 */
        r6 = q + 0x48u;
        r5 = q + 0x54u;
        r4 = r6;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr9 = rdf32(r5);
        r5 += 4u;
        fr7 = rdf32(r4);
        r4 += 4u;
        fr8 = rdf32(r5);
        r5 += 4u;
        fr10 = rdf32(0x8c0345e8u);
        fr4 = rdf32(r5);
        fr6 = rdf32(r4);
        fr0 = fr10;
        fr7 = fr0 * fr8 + fr7;
        fr6 = fr0 * fr4 + fr6;
        fr5 = fr0 * fr9 + fr5;
        wrf32(r4, fr6);
        r4 -= 4u;
        wrf32(r4, fr7);
        wrf32(r6, fr5);
    }

    /* 8c03455e: call 8c0612e4(r4 = q+0x6c) */
    a.r[0] = q + 0x6cu;
    fill_s(&a, sp);
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    wrf32(sp + 8u, fr0);
    fr3 = rdf32(0x8c0345ecu);
    fr2 = fr0;
    if (fr2 > fr3) {
        /* 8c034574 */
        fr4 = fr3;
        fr4 = fr4 / fr2;
        a.r[0] = q + 0x6cu;
        a.r[1] = q + 0x6cu;
        a.fr[0] = fr4;
        fill_s(&a, sp);
        (void)tc_call(0x8c033ecc, &a);
        a.r[0] = sp + 0x14u;
        a.r[1] = q + 0x24u;
        fill_s(&a, sp);
        (void)tc_call(0x8c063082u, &a);
        a.r[0] = q + 0x78u;
        a.r[1] = sp + 0x14u;
        a.r[2] = q + 0x6cu;
        fill_s(&a, sp);
        (void)tc_call(0x8c062d38u, &a);
    }

    /* 8c03459e: call 8c0612e4(r4 = q+0x78) */
    a.r[0] = q + 0x78u;
    fill_s(&a, sp);
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    fr3 = 0.0f;
    fr2 = fr0;
    wrf32(sp + 0x10u, fr0);
    if (fr2 > fr3) {
        /* 8c0345b2 */
        fr4 = rdf32(0x8c0345e8u);
        a.r[0] = q + 0x60u;
        a.r[1] = q + 0x78u;
        a.fr[0] = fr4;
        fill_s(&a, sp);
        (void)tc_call(0x8c033ecc, &a);
    }
    /* 8c0345d4: epilogue */
}
