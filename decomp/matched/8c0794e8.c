#include "tc_rt.h"

/* Zero every call-argument field of a TcArgs (integer, float, stack and rlo). */
static void clear_args(TcArgs *a)
{
    u32 i;

    for (i = 0u; i < 4u; i++) {
        a->r[i] = 0u;
        a->rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
}

/* Stack arguments at the call: the words at @(0,r15)..@(28,r15) with r15 = sp. */
static void load_stack(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0u; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c0794e8(u32 param_1, s32 param_2)
{
    TcArgs a;
    u32 base;
    u32 e;
    u32 f;
    u32 g;
    u32 fnp;
    u32 ret1;
    u32 target;
    s32 ftr4;
    s32 ftr5;
    s32 ftr6;
    s32 ftr7;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    base = (u32)param_2;
    e = 0x8cffe000u;

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-0x2c,r15 */
    wr32(e - 4u, sh4_r(13));
    wr32(e - 8u, 0u); /* saved PR: no runtime API for it */
    f = e - 0x34u;

    /* mov.l r4,@(0x10,r15) */
    wr32(f + 0x10u, param_1);

    /* mov.l @(0x48,r13),r3 ; tst ; bt epilogue */
    fnp = rd32(base + 0x48u);
    if (fnp == 0u) {
        return;
    }

    wr32(f + 0x28u, f + 0x0cu);
    wr32(f + 0x24u, f + 0x08u);
    wr32(f + 0x20u, f + 0x04u);
    wr32(f + 0x1cu, f);
    wr32(f + 0x18u, rd32(base + 0x1cu));
    wr32(f + 0x14u, rd32(f + 0x10u));

    /* mov.l r2,@-r15 : push F+0xc, r15 becomes g */
    g = f - 4u;
    wr32(g, rd32(f + 0x28u));

    /* jsr 0x8c077098 : r4 = param_1, r5 = *(param_2+0x1c), s0 = F+0xc */
    clear_args(&a);
    load_stack(&a, g);
    a.r[0] = rd32(g + 0x18u);
    a.r[1] = rd32(g + 0x1cu);
    ret1 = tc_call(0x8c077098u, &a);

    /* bsr 0x8c079768 : r4 = ret1, r5 = F, r6 = F+4, r7 = F+8, s0 = F+0xc */
    clear_args(&a);
    load_stack(&a, g);
    a.r[0] = ret1;
    a.r[1] = rd32(g + 0x20u);
    a.r[2] = rd32(g + 0x24u);
    a.r[3] = rd32(g + 0x28u);
    (void)tc_call(0x8c079768u, &a);

    /* add #4,r15 : r15 = F again */
    fr7 = rdf32(f + 0x0cu);
    fr6 = rdf32(f + 0x08u);
    ftr7 = sh4_ftrc(fr7);
    fr4 = rdf32(f + 0x00u);
    fr5 = rdf32(f + 0x04u);

    wrf32(0x8c110dfcu, fr4);
    wrf32(0x8c110e00u, fr5);
    wrf32(0x8c110e04u, fr6);
    wrf32(0x8c110e08u, fr7);

    ftr6 = sh4_ftrc(rdf32(0x8c110e04u));
    target = rd32(0x8c110df8u);
    ftr5 = sh4_ftrc(rdf32(0x8c110e00u));
    ftr4 = sh4_ftrc(rdf32(0x8c110dfcu));

    /* jsr @r2 (target from 0x8c110df8) : r4 = ftrc(fr4), r5 = ftrc(fr5), r6 = ftrc(fr6), r7 = ftrc(fr7) */
    clear_args(&a);
    load_stack(&a, f);
    a.r[0] = (u32)ftr4;
    a.r[1] = (u32)ftr5;
    a.r[2] = (u32)ftr6;
    a.r[3] = (u32)ftr7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    (void)tc_call(target, &a);

    /* jsr @r3 (function pointer at param_2+0x48) : r4 = param_1, r5 = *(param_2+0x1c) */
    target = rd32(base + 0x48u);
    clear_args(&a);
    load_stack(&a, f);
    a.r[0] = rd32(f + 0x10u);
    a.r[1] = rd32(base + 0x1cu);
    (void)tc_call(target, &a);

    /* jsr 0x8c0553fc : r4 = 0x8c0fc51c */
    clear_args(&a);
    load_stack(&a, f);
    a.r[0] = 0x8c0fc51cu;
    (void)tc_call(0x8c0553fcu, &a);
}
