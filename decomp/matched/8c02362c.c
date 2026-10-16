#include "tc_rt.h"

s32 fn_8c02362c(s32 param_1)
{
    TcArgs args = {0};

    if (param_1 == 0) {
        args.r[0] = 0x00000081u;
    } else {
        args.r[0] = 0x00080081u;
    }
    args.r[1] = 0;
    args.r[2] = 0x8c0a5ba8u;
    return (s32)tc_call(0x8c0234dau, &args);
    
}
