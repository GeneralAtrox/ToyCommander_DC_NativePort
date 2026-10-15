#include "tc_rt.h"

/* Single-precision square root, the fsqrt FRn instruction. */
f32 sqrtf(f32 x);

f32 fn_8c033f22(u32 param_r4)
{
    TcArgs args;
    f32 result;

    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    result = tc_callf(0x8c0612e4u, &args);
    return sqrtf(result);
}
