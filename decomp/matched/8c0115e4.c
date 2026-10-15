#include "tc_rt.h"

s32 fn_8c0115e4(u32 param_1)
{
    TcArgs args;
    f32 f0;
    f32 f3;

    args.r[0] = param_1 + 4u;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = rdf32(param_1);
    args.fr[1] = rdf32(param_1 + 4u);
    f0 = tc_callf(0x8c067fe0u, &args);
    f3 = rdf32(0x8c0117e4u);
    f0 = f0 * f3;
    return sh4_ftrc(f0);
}
