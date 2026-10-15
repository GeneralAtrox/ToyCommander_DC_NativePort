#include "tc_rt.h"

u32 fn_8c05d5d8(s32 param_3, u32 param_4, u32 param_5)
{
    u32 r13;
    u32 r15;
    u32 r0;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    r15 = 0x8cffe000u;
    r13 = (u32)param_3;
    wr32(r15 - 12u, param_5);
    wr32(r15 - 16u, param_4);
    wr32(r15 - 20u, 0x8c05e506u);

    args.r[0] = r13;
    args.r[1] = param_5;
    args.r[2] = param_4;
    r0 = tc_call(0x8c05e506u, &args);
    if (r0 == 0) {
        return 0;
    }

    fr6 = rdf32(r13 + 12u);
    fr5 = rdf32(r13 + 16u);
    fr7 = rdf32(r13 + 20u);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = -fr7;
    wrf32(r13 + 20u, fr4);
    wrf32(r13 + 16u, fr5);
    wrf32(r13 + 12u, fr6);
    return 1;
}
