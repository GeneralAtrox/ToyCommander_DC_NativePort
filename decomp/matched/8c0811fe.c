#include "tc_rt.h"

/* FPSCR.DN=1: a denormal operand counts as a zero of the same sign.
 * Used for the compare and add operands below. */
static f32 dn(f32 x)
{
    if (x < 1.17549435e-38f && x > -1.17549435e-38f) {
        return 0.0f * x;
    }
    return x;
}

/* Stack arguments of a call: the words at @(0..28,r15). */
static void fill_s(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

/* jsr 0x8c04f16c with fr4..fr7 set; returns fr0. */
static f32 call_ftn(u32 sp, f32 a4, f32 a5, f32 a6, f32 a7)
{
    TcArgs args;
    u32 i;
    for (i = 0; i < 4; i++) {
        args.r[i] = 0;
        args.rlo[i] = 0;
    }
    args.fr[0] = a4;
    args.fr[1] = a5;
    args.fr[2] = a6;
    args.fr[3] = a7;
    for (i = 4; i < 8; i++) {
        args.fr[i] = 0.0f;
    }
    fill_s(&args, sp);
    return tc_callf(0x8c04f16c, &args);
}

void fn_8c0811fe(u32 param_2)
{
    u32 r13;
    u32 sp;
    u32 r3;
    u32 r12;
    u32 r1;
    u32 r2;
    u32 g;
    u32 flg;
    u32 bits;
    u32 i;
    TcArgs args;
    s32 v;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr12;
    f32 fr13;
    f32 fr14;
    f32 fr15;
    f32 f3;
    f32 res;

    r13 = param_2;
    sp = 0x8cffdfdc;

    /* prologue: mov.l r13,@-r15 (the other pushes are not modelled) */
    wr32(0x8cffdffc, r13);

    /* mov.l @(0x2c,r13),r3 ; mov r3,r4 ; mov.l r3,@r15 */
    r3 = rd32(r13 + 0x2c);
    wr32(sp, r3);

    /* jsr 0x8c0b3784 with r4 = *(u32 *)r3 (delay slot mov.l @r4,r4) */
    args.r[0] = rd32(r3);
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    fill_s(&args, sp);
    r12 = tc_call(0x8c0b3784, &args);

    if (r12 == 0) {
        return;
    }

    /* 8c081228 */
    fr12 = rdf32(0x8c0812bc);
    fr13 = 1.0f;
    fr14 = rdf32(0x8c0812c0);
    v = (s32)(s16)rd16(r12 + 0x1c);
    fr15 = 1.0f;
    f3 = (f32)v;
    fr13 = -fr13;
    fr7 = dn(f3 + dn(fr12));
    fr4 = fr13;
    fr5 = fr15;
    fr6 = fr14;
    res = call_ftn(sp, fr4, fr5, fr6, fr7);
    wrf32(r13 + 0xc, res);

    /* call 2 */
    fr5 = fr13;
    v = (s32)(s16)rd16(r12 + 0x1e);
    f3 = (f32)v;
    fr7 = dn(f3 + dn(fr12));
    fr6 = fr14;
    res = call_ftn(sp, fr15, fr13, fr6, fr7);
    wrf32(r13 + 0x10, res);

    /* call 3 */
    fr13 = 0.0f;
    fr5 = fr15;
    bits = (u32)rd16(r12 + 0x1a);
    fr7 = (f32)(s32)bits;
    fr6 = fr14;
    res = call_ftn(sp, fr13, fr5, fr6, fr7);
    wrf32(r13 + 0x18, res);

    /* call 4 */
    fr5 = fr15;
    bits = (u32)rd16(r12 + 0x18);
    fr7 = (f32)(s32)bits;
    fr6 = fr14;
    res = call_ftn(sp, fr13, fr5, fr6, fr7);
    wrf32(r13 + 0x1c, res);

    /* compares and flag bits */
    fr6 = rdf32(0x8c0812c8);
    fr4 = rdf32(0x8c0812cc);
    fr5 = rdf32(r13 + 0xc);
    r1 = rd32(r12 + 0x8);
    bits = 0;
    if (dn(fr4) > dn(fr5)) {
        bits |= 0x40000000u;
    }
    bits |= r1;
    if (dn(fr5) > dn(fr6)) {
        bits |= 0x80000000u;
    }
    fr7 = rdf32(r13 + 0x10);
    if (dn(fr4) > dn(fr7)) {
        bits |= 0x20000000u;
    }
    if (dn(fr7) > dn(fr6)) {
        bits |= 0x10000000u;
    }
    wr32(r13, bits);

    flg = rd32(0x8c0fc0c4);
    if ((flg & 1u) != 0) {
        return;
    }

    /* 8c081310 epilogue, then 8c0811cc: r4 = r13 */
    r3 = 0x060eu;
    r2 = rd32(r13) & r3;
    g = rd32(0x8c0ad744);
    if (r2 == 0x060eu) {
        if (g == 0) {
            flg = rd32(0x8c0fc0c4);
            wr32(0x8c0fc0c4, flg | 1u);
            wr32(0x8c0ad744, r13);
        }
    } else {
        if (g == r13) {
            wr32(0x8c0ad744, 0);
            flg = rd32(0x8c0fc0c4);
            wr32(0x8c0fc0c4, flg & 0xfffffffeu);
        }
    }
}
