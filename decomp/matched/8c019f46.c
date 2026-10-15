#include "tc_rt.h"

f32 fn_8c019f46(u32 param_r4, s32 param_r5)
{
    TcArgs args = { { 0 }, { 0 } };
    f32 first;
    f32 second;

    args.r[0] = param_r4;
    args.r[1] = (u32)param_r5;

    args.fr[1] = rdf32((u32)param_r5 + 8);
    args.fr[0] = rdf32((u32)param_r5 + 4);
    first = tc_callf(0x8c067fe0u, &args);

    args.fr[1] = rdf32(param_r4 + 8);
    args.fr[0] = rdf32(param_r4 + 4);
    second = tc_callf(0x8c067fe0u, &args);

    return first - second;
}
