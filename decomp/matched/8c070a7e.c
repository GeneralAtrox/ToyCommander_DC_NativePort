#include "tc_rt.h"

u32 fn_8c070a7e(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    TcArgs args;
    u32 r0;

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    args.rlo[2] = 0;
    args.rlo[3] = 0;

    r0 = tc_call(0x8c070934u, &args);
    wr32(0x8c0fc3c0u, r0);
    return 0;
}
