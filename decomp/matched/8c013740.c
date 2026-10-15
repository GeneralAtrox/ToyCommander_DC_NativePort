#include "tc_rt.h"

void fn_8c013740(s32 param_r4)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u;
    u32 b;
    f32 fr0, fr2, fr3, fr4, fr5, fr6, fr7;

    /* entry: mov.l r13,@-r15; mov.l r12,@-r15; sts.l PR,@-r15; add #-0x30,r15.
       The caller's r13, r12 and PR are not visible to C, so these saves store 0. */
    wr32(sp - 4u, 0u);
    wr32(sp - 8u, 0u);
    wr32(sp - 12u, 0u);
    sp -= 0x3cu;

    b = rd32((u32)param_r4 + 0x108u) + 0x54u;

    wrf32(b + 0x48u, 0.0f);
    wrf32(b + 0x50u, 0.0f);
    wrf32(b + 0x4cu, 0.0f);
    wrf32(b + 0x60u, 0.0f);
    wrf32(b + 0x68u, 0.0f);
    wrf32(b + 0x64u, 0.0f);

    a.r[0] = b + 0x54u;
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    fr3 = fr0;
    wrf32(sp, fr0);
    if (fr3 > fr4) {
        fr7 = fr4;
        fr7 = fr7 / fr3;
        fr6 = rdf32(b + 0x54u);
        fr5 = rdf32(b + 0x58u);
        fr4 = rdf32(b + 0x5cu);
        fr4 = fr4 * fr7;
        fr6 = fr6 * fr7;
        fr5 = fr5 * fr7;
        wrf32(b + 0x5cu, fr4);
        wrf32(b + 0x58u, fr5);
        wrf32(b + 0x54u, fr6);
    }

    a.r[0] = b + 0x6cu;
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    wrf32(sp + 4u, fr0);
    fr4 = rdf32(0x8c013840u);
    fr3 = fr0;
    if (fr3 > fr4) {
        fr7 = fr4;
        fr7 = fr7 / fr3;
        fr6 = rdf32(b + 0x6cu);
        fr5 = rdf32(b + 0x70u);
        fr4 = rdf32(b + 0x74u);
        fr4 = fr4 * fr7;
        fr5 = fr5 * fr7;
        fr6 = fr6 * fr7;
        wrf32(b + 0x74u, fr4);
        wrf32(b + 0x70u, fr5);
        wrf32(b + 0x6cu, fr6);
        a.r[0] = sp + 0xcu;
        a.r[1] = b + 0x24u;
        tc_call(0x8c063082u, &a);
        a.r[0] = b + 0x78u;
        a.r[1] = sp + 0xcu;
        a.r[2] = b + 0x6cu;
        tc_call(0x8c062d38u, &a);
    }

    a.r[0] = b + 0x78u;
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    fr3 = 0.0f;
    fr2 = fr0;
    wrf32(sp + 8u, fr0);
    if (fr2 > fr3) {
        fr6 = rdf32(b + 0x78u);
        fr7 = rdf32(0x8c01384cu);
        fr5 = rdf32(b + 0x7cu);
        fr4 = rdf32(b + 0x80u);
        fr6 = fr6 * fr7;
        fr5 = fr5 * fr7;
        fr4 = fr4 * fr7;
        wrf32(b + 0x68u, fr4);
        wrf32(b + 0x64u, fr5);
        wrf32(b + 0x60u, fr6);
    }
}
