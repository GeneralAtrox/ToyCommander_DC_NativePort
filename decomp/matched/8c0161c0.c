#include "tc_rt.h"

/* Copies the words at @(0,r15)..@(28,r15) into the stack-argument slots. */
static void set_stack(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c0161c0(s32 param_1, s32 param_2, u32 param_3)
{
    /* r15 after the prologue: this function's frame in guest memory. */
    u32 sp = 0x8cffdfc0u;
    u32 g = 0x8c0a76c4u;
    u32 r3;
    u32 r9;
    f32 d;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    TcArgs a = { 0 };

    wr32(sp, (u32)param_2);

    d = (f32)(s32)(rd32(g) - rd32((u32)param_1 + 0x150u));
    if (0.0f > d) {
        fr7 = d;
        fr3 = rdf32(0x8c016214u);
        fr7 = fr7 + fr3;
    } else {
        fr7 = d;
    }

    fr6 = rdf32(0x8c016314u);
    fr4 = 1.0f;
    fr5 = 1.0f;
    fr4 = fr4 + fr4;

    a.r[0] = (u32)param_1;
    a.r[1] = (u32)param_2;
    a.r[2] = param_3;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    set_stack(&a, sp);
    fr0 = tc_callf(0x8c04f16cu, &a);

    fr3 = rdf32(0x8c01631cu);
    fr4 = fr0;
    fr4 = fr4 * fr3;
    wrf32(sp + 8, fr4);
    wrf32(sp + 4, fr4);

    r3 = ((u32)rd16(g) << 6) & 0xffffu;
    r9 = rd32(sp);
    wr32(sp, r3);
    r9 = r9 + 4;

    a = (TcArgs){ 0 };
    a.r[0] = sp + 0x1cu;
    a.r[1] = 0x2000u + r3;
    a.r[2] = param_3;
    set_stack(&a, sp);
    tc_call(0x8c014c98u, &a);

    fr3 = rdf32(sp + 0x1cu);
    wrf32(sp + 0x10u, fr3);
    fr3 = rdf32(sp + 0x20u);
    fr3 = -fr3;
    wrf32(sp + 0xcu, fr3);

    a = (TcArgs){ 0 };
    a.r[0] = sp + 0x1cu;
    a.r[1] = sp + 0x1cu;
    a.r[2] = sp + 4u;
    set_stack(&a, sp);
    tc_call(0x8c014caau, &a);

    a = (TcArgs){ 0 };
    a.r[0] = sp + 0xcu;
    a.r[1] = sp + 0xcu;
    a.r[2] = sp + 4u;
    set_stack(&a, sp);
    tc_call(0x8c014caau, &a);

    a = (TcArgs){ 0 };
    a.r[0] = sp + 4u;
    a.r[1] = r9;
    a.r[2] = sp + 0x1cu;
    set_stack(&a, sp);
    tc_call(0x8c014cd8u, &a);

    a = (TcArgs){ 0 };
    a.r[0] = sp + 0x1cu;
    a.r[1] = r9;
    set_stack(&a, sp);
    tc_call(0x8c014cc2u, &a);

    wr32(sp, sp + 0x14u);
    a = (TcArgs){ 0 };
    a.r[0] = sp + 0x14u;
    a.r[1] = r9;
    a.r[2] = sp + 0xcu;
    set_stack(&a, sp);
    tc_call(0x8c014cd8u, &a);

    a = (TcArgs){ 0 };
    a.r[0] = sp + 0xcu;
    a.r[1] = r9;
    set_stack(&a, sp);
    tc_call(0x8c014cc2u, &a);

    a = (TcArgs){ 0 };
    a.r[0] = sp + 0xcu;
    a.r[1] = r9;
    a.r[2] = sp + 0xcu;
    set_stack(&a, sp);
    tc_call(0x8c014d18u, &a);

    a = (TcArgs){ 0 };
    a.fr[0] = rdf32(0x8c016338u);
    set_stack(&a, sp);
    tc_call(0x8c014e04u, &a);

    fr6 = rdf32(sp + 0xcu);
    fr5 = rdf32(sp + 8u);
    fr7 = rdf32(sp + 0x10u);
    fr4 = rdf32(sp + 4u);
    a = (TcArgs){ 0 };
    a.r[0] = param_3;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    set_stack(&a, sp);
    tc_call(0x8c054adcu, &a);

    fr6 = rdf32(sp + 0x1cu);
    fr5 = rdf32(sp + 0x10u);
    fr7 = rdf32(sp + 0x20u);
    fr4 = rdf32(sp + 0xcu);
    a = (TcArgs){ 0 };
    a.r[0] = param_3;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    set_stack(&a, sp);
    tc_call(0x8c054adcu, &a);

    r3 = rd32(sp);
    fr5 = rdf32(sp + 0x20u);
    fr6 = rdf32(r3);
    fr7 = rdf32(r3 + 4u);
    fr4 = rdf32(sp + 0x1cu);
    a = (TcArgs){ 0 };
    a.r[0] = param_3;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    set_stack(&a, sp);
    tc_call(0x8c054adcu, &a);

    r3 = rd32(sp);
    fr5 = rdf32(sp + 8u);
    fr6 = rdf32(r3);
    fr7 = rdf32(r3 + 4u);
    fr4 = rdf32(sp + 4u);
    a = (TcArgs){ 0 };
    a.r[0] = param_3;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    set_stack(&a, sp);
    tc_call(0x8c054adcu, &a);

    a = (TcArgs){ 0 };
    a.fr[0] = 1.0f;
    set_stack(&a, sp);
    tc_call(0x8c014e04u, &a);
}
