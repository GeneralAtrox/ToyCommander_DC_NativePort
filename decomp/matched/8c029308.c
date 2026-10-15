#include "tc_rt.h"

/* Calls a guest function. r[0..3] = r4..r7, fr[0..4] = fr4..fr8, fr[5..7] unused (0),
 * s[0..7] = the words at @(0..28,r15) with r15 = sp at the call. */
static void call_guest(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7,
                       f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8)
{
    TcArgs args;
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    (void)tc_call(target, &args);
}

void fn_8c029308(u32 param_r4, s32 param_r5, u32 param_r6, s32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 sp = 0x8cffe000u; /* r15 at entry */
    u32 r2 = 0u;
    u32 r4 = param_r4;
    u32 r5 = (u32)param_r5;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r9 = 0xe0000000u;
    u32 r10 = 0xff000000u;
    u32 r12 = param_r6;
    u32 r13 = 0u;
    u32 fpul = 0u;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;

    /* Prologue: push r13, r12, r11, r10, r9, PR; then r15 -= 0x6c.
     * The entry values of those registers are not inputs, so the saved words are written as 0. */
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 0x6cu;

    wrf32(sp + 0x10u, param_fr4);
    wrf32(sp + 0x04u, param_fr5);
    wrf32(sp + 0x24u, param_fr6);
    wrf32(sp + 0x18u, param_fr7);
    wrf32(sp + 0x08u, param_fr8);
    wr32(sp + 0x0cu, (u32)param_r7);
    if (r5 == 0u) {
        return;
    }

    /* 8c029336 */
    wr8(r4, (u8)(rd8(r4) | 0x8u));
    wr32(r4 + 0x0cu, r5);
    if (r5 == 0u) {
        r6 = 0u;
    } else {
        r6 = rd32(r5 + 0x34u);
    }
    /* 8c029348 */
    if (r6 == 0u) {
        wr8(r4 + 0x0au, (u8)(rd8(r4 + 0x0au) | 0x8u));
    } else {
        wr8(r4 + 0x0au, (u8)(rd8(r4 + 0x0au) & 0xf7u));
    }

    /* 8c029356 */
    fr3 = 0.0f;
    fr5 = 1.0f;
    fr4 = 1.0f;
    wrf32(sp, fr3);
    fr4 = fr4 + fr4;
    if ((rd8(r4 + 0x0au) & 0x4u) == 0u) {
        wrf32(sp + 0x20u, fr5);
    } else {
        wrf32(sp + 0x20u, fr4);
    }
    if ((rd8(r4 + 0x0au) & 0x2u) == 0u) {
        wrf32(sp + 0x1cu, fr5);
    } else {
        wrf32(sp + 0x1cu, fr4);
    }

    /* 8c02939c */
    call_guest(0x8c0553fcu, sp, r4, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    r2 = rd32(sp + 0x0cu);
    if (r2 == 0u) {
        /* LAB_8c02953c */
        wr32(sp + 0x0cu, r10);
        wr32(sp + 0x14u, r12);
        fr6 = rdf32(sp + 0x08u);
        fr5 = rdf32(sp + 0x04u);
        fr4 = rdf32(sp + 0x10u);
        call_guest(0x8c028544u, sp, sp + 0x5cu, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f, 0.0f);
        fr3 = rdf32(sp);
        wrf32(sp + 0x54u, fr3);
        fr3 = rdf32(sp);
        wrf32(sp + 0x58u, fr3);
        sp -= 4u; wr32(sp, r9);
        r5 = sp + 0x58u;
        r6 = rd32(sp + 0x18u);
        r7 = rd32(sp + 0x10u);
        call_guest(0x8c0583a6u, sp, sp + 0x60u, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

        wr32(sp + 0x18u, r10);
        wr32(sp + 0x10u, r12);
        fr3 = rdf32(sp + 0x24u);
        wrf32(sp + 0x34u, fr3);
        fr6 = rdf32(sp + 0x0cu);
        fr5 = rdf32(sp + 0x08u);
        fr4 = rdf32(sp + 0x28u);
        call_guest(0x8c028544u, sp, sp + 0x60u, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f, 0.0f);
        fr3 = rdf32(sp + 0x34u);
        wrf32(sp + 0x58u, fr3);
        fr3 = rdf32(sp + 0x04u);
        wrf32(sp + 0x5cu, fr3);
        sp -= 4u; wr32(sp, r9);
        r5 = sp + 0x5cu;
        r6 = rd32(sp + 0x14u);
        r7 = rd32(sp + 0x1cu);
        call_guest(0x8c0583a6u, sp, sp + 0x64u, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        sp += 8u;

        fr8 = rdf32(sp + 0x1cu);
        fr6 = rdf32(sp + 0x08u);
        fr5 = rdf32(sp + 0x18u);
        r5 = r10;
        fr7 = rdf32(sp);
        fr4 = rdf32(sp + 0x10u);
        call_guest(0x8c0285c2u, sp, r12, r5, 0u, 0u, fr4, fr5, fr6, fr7, fr8);

        fr8 = rdf32(sp + 0x1cu);
        fr7 = rdf32(sp + 0x20u);
        fr6 = rdf32(sp + 0x08u);
        fr5 = rdf32(sp + 0x18u);
        r5 = r10;
        fr4 = rdf32(sp + 0x24u);
        call_guest(0x8c028602u, sp, r12, r5, 0u, 0u, fr4, fr5, fr6, fr7, fr8);
        return;
    }

    /* Main path (r2 != 0) */
    r6 = 0u - rd32(sp + 0x0cu);
    r5 = sp + 0x64u;
    r13 = sp + 0x54u;
    r4 = r5 + 0x04u;
    fpul = r6;
    r6 = sp + 0x5cu;
    sh4_fsca(fpul, &fr0, &fr1);
    wrf32(r4, fr0);
    r4 = sp + 0x64u;
    wrf32(r5, fr1);
    fr3 = rdf32(sp + 0x10u);
    fr6 = rdf32(sp + 0x24u);
    fr5 = rdf32(r4);
    r4 = r4 + 0x04u;
    r5 = r6;
    fr6 = fr6 - fr3;
    r5 = r5 + 0x04u;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr6;
    fr4 = fr4 * fr6;
    wrf32(r6, fr5);
    wrf32(r5, fr4);
    fr3 = rdf32(sp + 0x18u);
    fr2 = rdf32(sp + 0x04u);
    fr1 = rdf32(sp + 0x68u);
    fr2 = fr2 - fr3;
    fr2 = fr2 * fr1;
    wrf32(r13, fr2);
    fr3 = rdf32(sp + 0x04u);
    fr2 = rdf32(sp + 0x18u);
    fr1 = rdf32(sp + 0x64u);
    fr2 = fr2 - fr3;
    fr2 = fr2 * fr1;
    wrf32(r13 + 0x04u, fr2);
    wr32(sp + 0x0cu, r10);
    wr32(sp + 0x14u, r12);
    fr6 = rdf32(sp + 0x08u);
    fr5 = rdf32(sp + 0x04u);
    fr4 = rdf32(sp + 0x10u);
    call_guest(0x8c028544u, sp, sp + 0x44u, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f, 0.0f);

    fr3 = rdf32(sp);
    wrf32(sp + 0x3cu, fr3);
    fr3 = rdf32(sp);
    wrf32(sp + 0x40u, fr3);
    sp -= 4u; wr32(sp, r9);
    r5 = sp + 0x40u;
    r6 = rd32(sp + 0x18u);
    r7 = rd32(sp + 0x10u);
    call_guest(0x8c0583a6u, sp, sp + 0x48u, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    wr32(sp + 0x10u, r10);
    wr32(sp + 0x18u, r12);
    fr3 = rdf32(sp + 0x24u);
    wrf32(sp + 0x30u, fr3);
    fr6 = rdf32(sp + 0x0cu);
    fr3 = rdf32(sp + 0x64u);
    fr5 = rdf32(sp + 0x08u);
    fr5 = fr5 + fr3;
    fr3 = rdf32(sp + 0x60u);
    fr4 = rdf32(sp + 0x14u);
    fr4 = fr4 + fr3;
    call_guest(0x8c028544u, sp, sp + 0x48u, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f, 0.0f);

    fr3 = rdf32(sp + 0x30u);
    wrf32(sp + 0x40u, fr3);
    fr3 = rdf32(sp + 0x04u);
    wrf32(sp + 0x44u, fr3);
    sp -= 4u; wr32(sp, r9);
    r5 = sp + 0x44u;
    r6 = rd32(sp + 0x1cu);
    r7 = rd32(sp + 0x14u);
    call_guest(0x8c0583a6u, sp, sp + 0x4cu, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    wr32(sp + 0x14u, r10);
    wr32(sp + 0x1cu, r12);
    fr3 = rdf32(sp + 0x24u);
    wrf32(sp + 0x30u, fr3);
    fr6 = rdf32(sp + 0x10u);
    fr3 = rdf32(r13 + 0x04u);
    fr5 = rdf32(sp + 0x0cu);
    fr4 = rdf32(sp + 0x18u);
    fr5 = fr5 + fr3;
    fr3 = rdf32(r13);
    fr4 = fr4 + fr3;
    call_guest(0x8c028544u, sp, sp + 0x4cu, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f, 0.0f);

    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x44u, fr3);
    fr3 = rdf32(sp + 0x30u);
    wrf32(sp + 0x48u, fr3);
    sp -= 4u; wr32(sp, r9);
    r5 = sp + 0x48u;
    r6 = rd32(sp + 0x20u);
    r7 = rd32(sp + 0x18u);
    call_guest(0x8c0583a6u, sp, sp + 0x50u, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    wr32(sp + 0x20u, r10);
    wr32(sp + 0x18u, r12);
    fr3 = rdf32(sp + 0x28u);
    wrf32(sp + 0x40u, fr3);
    fr3 = rdf32(sp + 0x2cu);
    wrf32(sp + 0x44u, fr3);
    fr6 = rdf32(sp + 0x14u);
    fr3 = rdf32(sp + 0x6cu);
    fr2 = rdf32(sp + 0x10u);
    fr2 = fr2 + fr3;
    fr3 = rdf32(r13 + 0x04u);
    fr5 = fr2;
    fr5 = fr5 + fr3;
    fr3 = rdf32(sp + 0x68u);
    fr2 = rdf32(sp + 0x1cu);
    fr2 = fr2 + fr3;
    fr3 = rdf32(r13);
    fr4 = fr2;
    fr4 = fr4 + fr3;
    call_guest(0x8c028544u, sp, sp + 0x50u, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f, 0.0f);

    fr3 = rdf32(sp + 0x44u);
    wrf32(sp + 0x48u, fr3);
    fr3 = rdf32(sp + 0x40u);
    wrf32(sp + 0x4cu, fr3);
    sp -= 4u; wr32(sp, 0xf0000000u);
    r5 = sp + 0x4cu;
    r6 = rd32(sp + 0x1cu);
    r7 = rd32(sp + 0x24u);
    call_guest(0x8c0583a6u, sp, sp + 0x54u, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    sp += 0x10u;
}
