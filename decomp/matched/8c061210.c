#include "tc_rt.h"

f32 fn_8c061210(u32 param_r4)
{
    TcArgs args;
    u32 r4 = param_r4;

    args.fr[0] = rdf32(r4);
    r4 += 4;
    args.fr[1] = rdf32(r4);
    r4 += 4;
    args.fr[2] = rdf32(r4);

    args.r[0] = r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    return tc_callf(0x8c061216, &args);
}
