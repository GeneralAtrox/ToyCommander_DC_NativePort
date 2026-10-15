#include "tc_rt.h"

void fn_8c063f34(u32 param_r4, u32 param_r6, f32 param_fr4, u32 param_r5)
{
    /* r15 after the prologue (sts.l PR + add #-0x3c), as the harness sets it. */
    u32 sp = 0x8cffdfc0u;
    TcArgs a = {{0}, {0}};
    u32 r0;
    u32 r5;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    wr32(sp + 0x4u, param_r4);
    wr32(sp + 0x8u, param_r6);
    wrf32(sp, param_fr4);

    a.r[0] = sp + 0x2cu;
    a.r[1] = param_r5;
    a.r[2] = param_r6;
    tc_call(0x8c063a0cu, &a);

    r5 = rd32(sp + 0x8u);
    a.r[0] = sp + 0x1cu;
    a.r[1] = r5;
    tc_call(0x8c063a0cu, &a);

    a.r[0] = sp + 0x2cu;
    a.r[1] = sp + 0x1cu;
    a.r[2] = param_r6;
    fr0 = tc_callf(0x8c06377au, &a);

    fr3 = 0.0f;
    if (fr3 > fr0) {
        fr7 = rdf32(sp + 0x1cu);
        fr5 = rdf32(sp + 0x20u);
        fr6 = rdf32(sp + 0x24u);
        fr5 = -fr5;
        fr4 = fr6;
        fr4 = -fr4;
        fr7 = -fr7;
        wrf32(sp + 0x24u, fr4);
        wrf32(sp + 0x20u, fr5);
        wrf32(sp + 0x1cu, fr7);
        fr3 = rdf32(sp + 0x28u);
        fr3 = -fr3;
        wrf32(sp + 0x28u, fr3);
    }

    fr4 = rdf32(sp);
    a.r[0] = sp + 0xcu;
    a.r[1] = sp + 0x2cu;
    a.r[2] = sp + 0x1cu;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0638eau, &a);

    r5 = r0;
    a.r[0] = rd32(sp + 0x4u);
    a.r[1] = r5;
    tc_call(0x8c063e9eu, &a);
}
