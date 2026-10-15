#include "tc_rt.h"

s32 fn_8c065c4c(u32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    args.r[0] = param_1;
    args.r[1] = param_2;
    tc_call(0x8c063fd8, &args);

    args.r[0] = param_1;
    args.r[1] = param_2;
    return (s32)tc_call(0x8c063fe0, &args);
}
