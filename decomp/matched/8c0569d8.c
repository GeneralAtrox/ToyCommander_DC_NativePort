#include "tc_rt.h"

u32 fn_8c0569d8(u32 param_1, u32 param_2, u32 param_3, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs args;
    u32 result = 0;
    u32 local_18;

    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr6;
    args.fr[3] = param_fr7;
    local_18 = tc_call(0x8c05698a, &args);
    if (local_18 != 0) {
        args.r[0] = param_1;
        args.r[1] = local_18;
        args.r[2] = param_2;
        args.r[3] = param_3;
        result = tc_call(0x8c056818, &args);
        args.r[0] = 0x8cffdfe8;
        tc_call(0x8c0569b8, &args);
    }
    return result;
}
