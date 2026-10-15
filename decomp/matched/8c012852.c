#include "tc_rt.h"

/* Argument block for a call: r4..r7 as the original has them at the jsr, and the
 * words at @(0..28,r15) as the stack arguments. */
static TcArgs call_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    return args;
}

void fn_8c012852(s32 param_r4, s32 param_r5, u32 param_r6, u32 param_r7, s32 param_7, s32 param_8, f32 param_fr4)
{
    TcArgs a;
    u32 sp;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r10;
    u32 r12;
    u32 r13;
    s32 fpul;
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
    f32 fr10;

    /* the stack arguments are read from guest memory at @(0x64,r15) and @(0x6c,r15) */
    (void)param_7;
    (void)param_8;

    /* r15 after the prologue: entry 0x8cffe000 minus the 0x14 pushed bytes and the 0x50 frame */
    sp = 0x8cffdf9cu;
    r12 = (u32)param_r4;
    r10 = (u32)param_r5;
    r13 = param_r6;

    wr32(sp + 0x8u, param_r7);
    wrf32(sp + 0xcu, param_fr4);
    r3 = rd32(r10 + 0x250u);

    if (r3 != 0) {
        r4 = r12 + 0x24u;
        r6 = r13;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr6 = rdf32(r6);
        r6 += 4u;
        r7 = sp + 0x44u;
        fr8 = rdf32(r4);
        r4 += 4u;
        fr7 = rdf32(r6);
        r6 += 4u;
        fr9 = fr9 - fr6;
        fr5 = rdf32(r4);
        r5 = r7;
        fr4 = rdf32(r6);
        fr8 = fr8 - fr7;
        r5 += 8u;
        r4 = sp;
        fr5 = fr5 - fr4;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr8);
        wrf32(r7, fr9);
        a = call_args(sp, sp + 0x44u, r5, r6, r7);
        fr0 = tc_callf(0x8c0612e4u, &a);

        fr0 = sh4_fsqrt_rm(fr0);
        fr4 = fr0;
        fr2 = fr4;
        wrf32(sp, fr4);
        fr3 = rdf32(r10 + 0x254u);
        if (fr3 > fr2) {
            r4 = r13;
            fr0 = rdf32(0x8c012990u);
            r7 = r12 + 0x24u;
            r5 = r7 + 8u;
            fr3 = rdf32(r10 + 0x254u);
            fr3 = fr3 * fr0;
            fr0 = rdf32(0x8c012994u);
            fr3 = fr0 * fr2 + fr3;
            fr10 = fr3;
            fr10 = -fr10;
            fr0 = fr10;
            wrf32(sp, fr3);
            r6 = rd32(sp + 0x64u);
            fr8 = rdf32(r4);
            r4 += 4u;
            r6 += 0xcu;
            fr6 = rdf32(r6);
            r6 += 4u;
            fr9 = rdf32(r4);
            r4 += 4u;
            fr7 = rdf32(r6);
            r6 += 4u;
            fr8 = fr0 * fr6 + fr8;
            fr5 = rdf32(r4);
            fr4 = rdf32(r6);
            fr9 = fr0 * fr7 + fr9;
            fr5 = fr0 * fr4 + fr5;
            wrf32(r5, fr5);
            r5 -= 4u;
            wrf32(r5, fr9);
            wrf32(r7, fr8);
        }

        /* 0x8c0128f4 */
        r4 = r12 + 0x24u;
        r6 = r13;
        r7 = sp + 0x38u;
        r5 = r7 + 8u;
        fr3 = rdf32(sp);
        wrf32(r10 + 0x254u, fr3);
        fr7 = rdf32(r6);
        r6 += 4u;
        fr8 = rdf32(r4);
        r4 += 4u;
        fr6 = rdf32(r6);
        r6 += 4u;
        fr9 = rdf32(r4);
        r4 += 4u;
        fr8 = fr8 - fr7;
        fr4 = rdf32(r6);
        fr5 = rdf32(r4);
        fr9 = fr9 - fr6;
        r4 = sp;
        fr5 = fr5 - fr4;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr9);
        wrf32(r7, fr8);
        r5 = rd32(sp + 0x64u) + 0xcu;
        a = call_args(sp, sp + 0x38u, r5, r6, r7);
        fr0 = tc_callf(0x8c0612cc, &a);

        fr3 = rdf32(sp + 0xcu);
        fr0 = fr0 / fr3;
        wrf32(sp + 0x10u, fr0);
        a = call_args(sp, sp + 0x14u, r12, r6, r7);
        tc_call(0x8c062e1e, &a);

        r2 = rd32(sp + 0x6cu);
        fr2 = rdf32(sp + 0x10u);
        fpul = (s32)r2;
        fr3 = (f32)fpul;
        fr3 = fr3 * fr2;
        fr3 = -fr3;
        fpul = sh4_ftrc(fr3);
        r6 = (u32)fpul;
        a = call_args(sp, sp + 0x14u, sp + 0x14u, r6, r7);
        tc_call(0x8c0630ae, &a);
        a = call_args(sp, r12, sp + 0x14u, r12, r7);
        tc_call(0x8c06161c, &a);

        fr2 = rdf32(sp);
        fr3 = rdf32(0x8c0129a8u);
        if (fr3 > fr2) {
            wr32(r10 + 0x250u, 0);
            fr2 = 0.0f;
            wrf32(r10 + 0x254u, fr2);
        }
    } else {
        fr3 = rdf32(0x8c012afcu);
        fr2 = rdf32(r10 + 0x254u);
        fr2 = fr2 * fr3;
        wrf32(r10 + 0x254u, fr2);
        fr2 = rdf32(0x8c012b00u);
        fr1 = rdf32(r10 + 0x254u);
        if (fr2 > fr1) {
            fr1 = 0.0f;
            wrf32(r10 + 0x254u, fr1);
        }
    }

    /* 0x8c0129c8 */
    r4 = r12 + 0x24u;
    r6 = rd32(sp + 0x8u);
    r7 = sp + 0x44u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    r5 = r7 + 8u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr8 = fr8 - fr6;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr9 = fr9 - fr7;
    r4 = sp;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    a = call_args(sp, sp + 0x44u, r5, r6, r7);
    fr0 = tc_callf(0x8c0612e4u, &a);

    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = fr0;
    wrf32(sp + 0x4u, fr4);
    fr3 = rdf32(0x8c012b00u);
    fr1 = fr4;
    fr2 = rdf32(r10 + 0x24cu);
    fr2 = fr2 + fr3;
    if (fr1 > fr2) {
        /* 0x8c012a0c */
        r4 = sp;
        fr0 = rdf32(0x8c012afcu);
        fr2 = rdf32(r10 + 0x24cu);
        fr2 = fr2 * fr0;
        fr0 = rdf32(0x8c012b04u);
        fr2 = fr0 * fr1 + fr2;
        wrf32(sp + 0x4u, fr2);
        a = call_args(sp, sp + 0x44u, r5, r6, r7);
        fr0 = tc_callf(0x8c0612e4u, &a);

        fr0 = sh4_fsrra(fr0);
        r6 = sp;
        r4 = rd32(sp + 0x8u);
        r6 = sp + 0x44u;
        fr10 = rdf32(sp + 0x4u);
        fr7 = rdf32(r6);
        r6 += 4u;
        r7 = r12;
        fr8 = rdf32(r4);
        r4 += 4u;
        r7 += 0x24u;
        fr4 = fr0;
        fr10 = fr10 * fr4;
        fr9 = rdf32(r4);
        r4 += 4u;
        r5 = r7;
        fr6 = rdf32(r6);
        r6 += 4u;
        r5 += 8u;
        fr5 = rdf32(r4);
        fr4 = rdf32(r6);
        fr0 = fr10;
        fr8 = fr0 * fr7 + fr8;
        fr5 = fr0 * fr4 + fr5;
        fr9 = fr0 * fr6 + fr9;
        wrf32(r5, fr5);
        r5 -= 4u;
        wrf32(r5, fr9);
        wrf32(r7, fr8);
    }

    /* 0x8c012a58 */
    fr3 = rdf32(sp + 0x4u);
    wrf32(r10 + 0x24cu, fr3);
}
