#include "tc_rt.h"

s32 fn_8c0286fe(u32 param_r4, u32 param_r5)
{
    TcArgs args;

    args.r[0] = param_r4;
    args.r[1] = param_r5;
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

    /* mov.l 0x8c0287dc,r3 ; jmp @r3 (tail call to 0x8c067988, r4/r5 unchanged) */
    return (s32)tc_call(0x8c067988u, &args);
}
