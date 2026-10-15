#include "tc_rt.h"

/* Argument block for a call made with r15 = sp: r4..r7, fr4, and the words at @(0..28,r15). */
static void prep_args(TcArgs *a, u32 sp, u32 r4v, u32 r5v, u32 r6v, u32 r7v, f32 fr4v)
{
    u32 i;

    a->r[0] = r4v;
    a->r[1] = r5v;
    a->r[2] = r6v;
    a->r[3] = r7v;
    a->fr[0] = fr4v;
    for (i = 1; i < 8; i++) {
        a->fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

/* cmp/pz on the three ftrc results at @(0,r15), @(4,r15), @(8,r15). */
static int all_nonneg(u32 sp)
{
    return (s32)rd32(sp) >= 0 && (s32)rd32(sp + 4u) >= 0 && (s32)rd32(sp + 8u) >= 0;
}

/* Loop test: F0 < r6, F4 < r7, F8 < @(0xc8,r15), all signed. */
static int loop_ok(u32 sp)
{
    return (s32)rd32(sp) < (s32)rd32(sp + 0x54u) &&
           (s32)rd32(sp + 4u) < (s32)rd32(sp + 0x50u) &&
           (s32)rd32(sp + 8u) < (s32)rd32(sp + 0xc8u);
}

void fn_8c060808(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s7, f32 param_fr4)
{
    TcArgs args;
    /* r15 is 0x8cffe000 at entry; 7 pushes (28 bytes), then add #-148: sp is the frame base. */
    u32 sp = 0x8cffe000u - 176u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6 = param_r6;
    u32 r7 = param_r7;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 ret = 0u;
    s32 fpul = 0;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr5 = 0.0f;
    int t = 0;

    (void)param_s7;

    /* prologue: frame slots and the pointers kept in them */
    wr32(sp + 0x54u, r6);
    wr32(sp + 0x50u, r7);
    wr32(sp + 0x60u, sp + 0x44u);
    wr32(sp + 0x68u, sp + 0x40u);
    wr32(sp + 0x74u, sp + 0x3cu);
    r8 = sp + 0x34u;
    r9 = sp + 0x2cu;
    r10 = sp + 0x30u;
    wr32(sp + 0x58u, sp + 0x38u);
    wr32(sp + 0x0cu, sp + 0x28u);
    wr32(sp + 0x10u, sp + 0x24u);
    wr32(sp + 0x4cu, sp + 0x1cu);
    wr32(sp + 0x80u, sp + 0x18u);
    wr32(sp + 0x48u, sp + 0x14u);
    wr32(sp + 0x70u, sp + 0x08u);
    wr32(sp + 0x78u, sp + 0x04u);
    wr32(sp + 0x7cu, sp);
    r11 = sp + 0x20u;
    r12 = sp + 0xbcu;
    wrf32(sp + 0x84u, fr4);
    wr32(sp + 0x5cu, r5);
    wr32(sp + 0x6cu, r4);
    wr32(sp + 0x64u, sp + 0xb0u);

    /* first batch of calls */
    r4 = sp + 0xbcu;
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c063588u, &args);

    fr4 = rdf32(sp + 0x84u);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0635e0u, &args);

    r4 = rd32(sp + 0x64u);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0635e8u, &args);

    r4 = rd32(sp + 0x6cu);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c063606u, &args);

    r4 = rd32(sp + 0x5cu);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c06363cu, &args);

    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c06366cu, &args);

    /* ftrc of fr14, fr13, fr12 into the frame */
    fpul = sh4_ftrc(sh4_fr(14));
    r3 = rd32(sp + 0x48u);
    r13 = 0u;
    r2 = (u32)fpul;
    fpul = sh4_ftrc(sh4_fr(13));
    wr32(r3, r2);
    r2 = (u32)fpul;
    fpul = sh4_ftrc(sh4_fr(12));
    r3 = rd32(sp + 0x80u);
    wr32(r3, r2);
    r2 = (u32)fpul;
    r3 = rd32(sp + 0x4cu);
    wr32(r3, r2);
    r3 = rd32(sp + 0x7cu);
    wr32(r11, r3);
    r3 = rd32(sp + 0x78u);
    r2 = rd32(sp + 0x10u);
    wr32(r2, r3);
    r3 = rd32(sp + 0x70u);
    r2 = rd32(sp + 0x0cu);
    wr32(r2, r3);
    wr32(sp + 0x4cu, 1u);
    wr32(sp + 0x48u, 2u);

    /* second batch of calls */
    r4 = r12;
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c063588u, &args);

    r4 = rd32(sp + 0x5cu);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c06363cu, &args);

    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0636deu, &args);

    r4 = r12;
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0635b8u, &args);

    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0636a8u, &args);

    r4 = sp + 0x88u;
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0635b8u, &args);

    /* compare frame floats; maybe swap the indices kept in the frame */
    fr3 = rdf32(sp + 0x88u);
    fr2 = rdf32(sp + 0x8cu);
    t = fr2 > fr3;
    if (t) {
        r4 = r13;
        r13 = rd32(sp + 0x4cu);
        wr32(sp + 0x4cu, r4);
        r3 = rd32(sp + 0x10u);
        r4 = rd32(r11);
        r2 = rd32(r3);
        wr32(r11, r2);
        r3 = rd32(sp + 0x10u);
        wr32(r3, r4);
    }

    r2 = r13 << 2;
    fr3 = rdf32(sp + 0x88u + r2);
    fr2 = rdf32(sp + 0x90u);
    t = fr2 > fr3;
    if (t) {
        r4 = r13;
        r13 = rd32(sp + 0x48u);
        wr32(sp + 0x48u, r4);
        r3 = rd32(sp + 0x0cu);
        r4 = rd32(r11);
        r2 = rd32(r3);
        wr32(r11, r2);
        r3 = rd32(sp + 0x0cu);
        wr32(r3, r4);
    }

    fr5 = rdf32(0x8c060b00u);
    r2 = sp + 0x88u;
    r3 = rd32(sp + 0x4cu);
    r3 = r3 << 2;
    r11 = 0x8c0a0ee4u;
    r13 = r13 << 2;
    r2 = r2 + r3;
    wr32(sp + 0x0cu, r3);
    wr32(sp + 0x10u, r13);
    fr3 = rdf32(r2);
    t = fr3 > fr5;
    fr4 = 0.0f;
    if (t) {
        r2 = sp + 0x88u + r3;
        r1 = sp + 0x88u;
        fr2 = rdf32(r2);
        fr3 = rdf32(r1 + rd32(sp + 0x10u));
        fr3 = fr3 / fr2;
        wrf32(r8, fr3);
        wrf32(r9, fr4);
    } else {
        wrf32(r8, fr4);
        fr3 = rdf32(r11);
        wrf32(r9, fr3);
    }

    r13 = rd32(sp + 0x48u);
    r13 = r13 << 2;
    fr3 = rdf32(sp + 0x88u + r13);
    t = fr3 > fr5;
    if (t) {
        r2 = rd32(sp + 0x58u);
        r3 = rd32(sp + 0x10u);
        fr3 = rdf32(sp + 0x88u + r3);
        fr2 = rdf32(sp + 0x88u + r13);
        fr3 = fr3 / fr2;
        wrf32(r2, fr3);
        wrf32(r10, fr4);
    } else {
        r2 = rd32(sp + 0x58u);
        wrf32(r2, fr4);
        fr3 = rdf32(r11);
        wrf32(r10, fr3);
    }

    /* third batch of calls */
    r4 = rd32(sp + 0x64u);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c063588u, &args);

    r4 = rd32(sp + 0x6cu);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c063606u, &args);

    r4 = rd32(sp + 0x5cu);
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c06363cu, &args);

    /* 0x8c068140 takes fr4 and pushes one stack word: r15 = sp - 4 during the call */
    r2 = rd32(sp + 0x7cu);
    wr32(sp - 4u, r2);
    fr4 = sh4_fr(14);
    prep_args(&args, sp - 4u, r4, r5, r6, r7, fr4);
    fr0 = tc_callf(0x8c068140u, &args);
    fpul = sh4_ftrc(fr0);
    wrf32(sp + 0x88u, fr0);
    r1 = rd32(sp - 4u);
    wr32(r1, (u32)fpul);

    r2 = rd32(sp + 0x78u);
    wr32(sp - 4u, r2);
    fr4 = sh4_fr(13);
    prep_args(&args, sp - 4u, r4, r5, r6, r7, fr4);
    fr0 = tc_callf(0x8c068140u, &args);
    fpul = sh4_ftrc(fr0);
    wrf32(sp + 0x8cu, fr0);
    r1 = rd32(sp - 4u);
    wr32(r1, (u32)fpul);

    r2 = rd32(sp + 0x70u);
    wr32(sp - 4u, r2);
    fr4 = sh4_fr(12);
    prep_args(&args, sp - 4u, r4, r5, r6, r7, fr4);
    fr0 = tc_callf(0x8c068140u, &args);
    fpul = sh4_ftrc(fr0);
    r4 = 0x88u;
    wrf32(sp + 0x90u, fr0);
    r1 = rd32(sp - 4u);
    wr32(r1, (u32)fpul);

    /* last three calls, then the compare on the frame floats at @(0x10,r15) */
    r4 = 0x88u + sp;
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c063606u, &args);

    r4 = sp + 0x88u;
    prep_args(&args, sp, r4, r5, r6, r7, fr4);
    tc_call(0x8c0635b8u, &args);

    r3 = rd32(sp + 0x10u);
    fr4 = rdf32(sp + 0x88u + r3);
    fr3 = rdf32(r12 + r3);
    fr2 = 0.0f;
    t = fr2 > fr3;
    r4 = 0xffffffffu;
    if (t) {
        r2 = rd32(sp + 0x74u);
        wr32(r2, r4);
    } else {
        fr3 = fr4;
        r2 = rd32(sp + 0x74u);
        r3 = 1u;
        fr4 = 1.0f;
        wr32(r2, r3);
        fr4 = fr4 - fr3;
    }

    r3 = rd32(sp + 0x0cu);
    fr5 = rdf32(sp + 0x88u + r3);
    fr3 = rdf32(r12 + r3);
    fr2 = 0.0f;
    t = fr2 > fr3;
    if (t) {
        r2 = rd32(sp + 0x68u);
        wr32(r2, r4);
    } else {
        fr3 = fr5;
        r2 = rd32(sp + 0x68u);
        r3 = 1u;
        fr5 = 1.0f;
        wr32(r2, r3);
        fr5 = fr5 - fr3;
    }

    fr2 = rdf32(r9);
    fr3 = rdf32(r11);
    t = fr2 == fr3;
    if (!t) {
        fr3 = rdf32(r8);
        fr3 = fr3 * fr5;
        fr3 = fr3 - fr4;
        wrf32(r9, fr3);
    }

    fr5 = rdf32(sp + 0x88u + r13);
    fr3 = rdf32(r12 + r13);
    fr2 = 0.0f;
    t = fr2 > fr3;
    if (t) {
        r2 = rd32(sp + 0x60u);
        wr32(r2, r4);
    } else {
        fr3 = fr5;
        r2 = rd32(sp + 0x60u);
        r3 = 1u;
        fr5 = 1.0f;
        wr32(r2, r3);
        fr5 = fr5 - fr3;
    }

    fr2 = rdf32(r10);
    fr3 = rdf32(r11);
    t = fr2 == fr3;
    if (!t) {
        r2 = rd32(sp + 0x58u);
        fr3 = rdf32(r2);
        fr3 = fr3 * fr5;
        fr3 = fr3 - fr4;
        wrf32(r10, fr3);
    }

    if (!all_nonneg(sp)) {
        return;
    }
    if (!loop_ok(sp)) {
        return;
    }

    /* loop body: indirect call through @(0xcc,r15) */
    for (;;) {
        r5 = rd32(sp + 4u);
        r2 = rd32(sp + 0xccu);
        r6 = rd32(sp + 8u);
        r7 = rd32(sp + 0xd0u);
        r4 = rd32(sp);
        prep_args(&args, sp, r4, r5, r6, r7, fr4);
        ret = tc_call(r2, &args);
        if (ret == 0u) {
            return;
        }

        r3 = rd32(sp);
        r2 = rd32(sp + 0x14u);
        if (r3 == r2) {
            r1 = rd32(sp + 4u);
            r3 = rd32(sp + 0x18u);
            if (r1 == r3) {
                r2 = rd32(sp + 8u);
                r1 = rd32(sp + 0x1cu);
                if (r2 == r1) {
                    return;
                }
            }
        }

        r6 = rd32(sp + 0x44u);
        r4 = sp + 0x2cu;
        r11 = rd32(sp + 0x40u);
        fr2 = rdf32(r4);
        fr3 = 0.0f;
        t = fr3 > fr2;
        fr4 = rdf32(sp + 0x38u);
        r5 = sp + 0x30u;
        r7 = rd32(sp + 0x3cu);
        r12 = rd32(sp + 0x24u);
        fr5 = rdf32(sp + 0x34u);
        r10 = rd32(sp + 0x28u);
        r13 = rd32(sp + 0x20u);
        if (!t) {
            fr2 = rdf32(r5);
            t = fr3 > fr2;
        }
        if (t) {
            fr2 = rdf32(r4);
            fr3 = rdf32(r5);
            t = fr3 > fr2;
            if (t) {
                r2 = rd32(r12);
                r2 = r2 + r11;
                wr32(r12, r2);
                fr3 = rdf32(r4);
                fr3 = fr3 + fr5;
                wrf32(r4, fr3);
            } else {
                r2 = rd32(r10);
                r2 = r2 + r6;
                wr32(r10, r2);
                fr3 = rdf32(r5);
                fr3 = fr3 + fr4;
                wrf32(r5, fr3);
            }
        } else {
            fr3 = 1.0f;
            r2 = rd32(r13);
            r2 = r2 + r7;
            wr32(r13, r2);
            fr2 = rdf32(r4);
            fr2 = fr2 - fr3;
            wrf32(r4, fr2);
            fr1 = rdf32(r5);
            fr1 = fr1 - fr3;
            wrf32(r5, fr1);
        }

        if (!all_nonneg(sp)) {
            return;
        }
        if (!loop_ok(sp)) {
            return;
        }
    }
}
