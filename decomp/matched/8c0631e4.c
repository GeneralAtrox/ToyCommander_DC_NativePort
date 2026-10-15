#include "tc_rt.h"

s32 fn_8c0631e4(s32 param_3, s32 param_4)
{
    TcArgs args = {0};
    u32 p = (u32)param_3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    args.r[0] = (u32)param_3;
    args.r[1] = (u32)param_4;
    (void)tc_call(0x8c062e1e, &args);

    args.r[0] = p + 0x24;
    args.r[1] = p;
    args.r[2] = (u32)param_4 + 0x24;
    (void)tc_call(0x8c062d38, &args);

    fr6 = rdf32(p + 0x24);
    fr5 = rdf32(p + 0x28);
    fr4 = rdf32(p + 0x2c);

    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = -fr4;

    wrf32(p + 0x2c, fr4);
    wrf32(p + 0x28, fr5);
    wrf32(p + 0x24, fr6);

    return param_3;
}
