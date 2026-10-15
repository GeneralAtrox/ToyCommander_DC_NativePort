#include "tc_rt.h"

u32 fn_8c05d768(s32 param_3, u32 param_4, u32 param_5)
{
    u32 sp = 0x8cffe000u - 0x14u;
    u32 r13 = (u32)param_3;
    TcArgs args;
    u32 r0;
    u32 i;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    wr32(sp + 0x8u, param_5);
    wr32(sp + 0x4u, param_4);
    wr32(sp, 0x8c05e794u);

    args.r[0] = r13;
    args.r[1] = param_5;
    args.r[2] = param_4;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    r0 = tc_call(0x8c05e794u, &args);

    if (r0 == 0u) {
        return 0u;
    }

    fr6 = rdf32(r13 + 0xcu);
    fr5 = rdf32(r13 + 0x10u);
    fr7 = rdf32(r13 + 0x14u);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(r13 + 0x14u, fr4);
    wrf32(r13 + 0x10u, fr5);
    wrf32(r13 + 0xcu, fr6);
    return 1u;
}
