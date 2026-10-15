#include "tc_rt.h"

void fn_8c02993c(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    TcArgs args = {0};

    args.r[0] = 0x8c0fc56c;
    tc_call(0x8c0553fc, &args);

    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr8;
    tc_call(0x8c028566, &args);

    args.r[0] = param_r5;
    args.fr[0] = param_fr6;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr8;
    tc_call(0x8c028566, &args);

    args.r[0] = param_r7;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr7;
    args.fr[2] = param_fr8;
    tc_call(0x8c028566, &args);

    args.r[0] = param_r6;
    args.fr[0] = param_fr6;
    args.fr[1] = param_fr7;
    args.fr[2] = param_fr8;
    tc_call(0x8c028594, &args);
}
