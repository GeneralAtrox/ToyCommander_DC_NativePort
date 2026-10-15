#include "tc_rt.h"

static TcArgs args_of(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };
    return a;
}

void fn_8c03c280(s32 param_r4)
{
    u32 base = (u32)param_r4;
    u32 sp = 0x8cffdfc4u; /* r15 after the prologue: 0x8cffe000 - 0x0c - 0x30 */
    u32 x;
    TcArgs args;
    f32 fr0, fr2, fr3, fr4, fr5, fr6, fr7;

    x = rd32(base + 0x108u) + 0x54u;
    fr5 = 0.0f;
    fr4 = fr5;
    wrf32(x + 0x48u, fr4);
    wrf32(x + 0x50u, fr4);
    wrf32(x + 0x4cu, fr4);
    wrf32(x + 0x60u, fr4);
    wrf32(x + 0x68u, fr4);
    wrf32(x + 0x64u, fr4);

    args = args_of(x + 0x54u, 0u, 0u);
    fr0 = tc_callf(0x8c0612e4u, &args);
    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    fr3 = fr0;
    wrf32(sp + 4u, fr0);
    if (fr3 > fr4) {
        fr7 = fr4;
        fr7 = fr7 / fr3;
        fr5 = rdf32(x + 0x54u);
        fr6 = rdf32(x + 0x58u);
        fr4 = rdf32(x + 0x5cu);
        fr4 = fr4 * fr7;
        fr5 = fr5 * fr7;
        fr6 = fr6 * fr7;
        wrf32(x + 0x5cu, fr4);
        wrf32(x + 0x58u, fr6);
        wrf32(x + 0x54u, fr5);
    }

    args = args_of(x + 0x6cu, 0u, 0u);
    fr0 = tc_callf(0x8c0612e4u, &args);
    fr0 = sh4_fsqrt_rm(fr0);
    fr3 = fr0;
    wrf32(sp, fr0);
    fr4 = rdf32(0x8c03c390u);
    if (fr3 > fr4) {
        fr7 = fr4;
        fr7 = fr7 / fr3;
        fr6 = rdf32(x + 0x6cu);
        fr5 = rdf32(x + 0x70u);
        fr4 = rdf32(x + 0x74u);
        fr4 = fr4 * fr7;
        fr5 = fr5 * fr7;
        fr6 = fr6 * fr7;
        wrf32(x + 0x74u, fr4);
        wrf32(x + 0x70u, fr5);
        wrf32(x + 0x6cu, fr6);
        args = args_of(sp + 0x0cu, x + 0x24u, 0u);
        tc_call(0x8c063082u, &args);
        args = args_of(x + 0x78u, sp + 0x0cu, x + 0x6cu);
        tc_call(0x8c062d38u, &args);
    }

    args = args_of(x + 0x78u, 0u, 0u);
    fr0 = tc_callf(0x8c0612e4u, &args);
    fr0 = sh4_fsqrt_rm(fr0);
    fr3 = 0.0f;
    fr2 = fr0;
    wrf32(sp + 8u, fr0);
    if (fr2 > fr3) {
        fr6 = rdf32(x + 0x78u);
        fr7 = rdf32(0x8c03c39cu);
        fr5 = rdf32(x + 0x7cu);
        fr6 = fr6 * fr7;
        fr4 = rdf32(x + 0x80u);
        fr5 = fr5 * fr7;
        fr4 = fr4 * fr7;
        wrf32(x + 0x68u, fr4);
        wrf32(x + 0x64u, fr5);
        wrf32(x + 0x60u, fr6);
    }
}
