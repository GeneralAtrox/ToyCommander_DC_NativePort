#include "tc_rt.h"

f32 fn_8c019f14(u32 param_r4, u32 param_r5)
{
    TcArgs args;
    f32 first;
    f32 second;

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = 0;

    args.fr[1] = rdf32(param_r5 + 8);
    args.fr[0] = rdf32(param_r5);
    first = tc_callf(0x8c067fe0, &args);

    args.fr[1] = rdf32(param_r4 + 8);
    args.fr[0] = rdf32(param_r4);
    second = tc_callf(0x8c067fe0, &args);

    return first - second;
}
