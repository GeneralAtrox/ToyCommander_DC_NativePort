#include "tc_rt.h"

f32 fn_8c01bf38(u32 param_r4)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffdff4u;
    f32 first;
    f32 second;

    wr32(r15, param_r4);
    args.r[0] = param_r4;
    first = tc_callf(0x8c01c0e8u, &args);
    wrf32(r15 + 4u, first);
    args.r[0] = rd32(r15);
    second = tc_callf(0x8c01c0e8u, &args);
    return rdf32(r15 + 4u) + second;
}
