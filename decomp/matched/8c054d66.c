#include "tc_rt.h"

void fn_8c054d66(u32 param_1, u32 param_2)
{
    TcArgs args = {0};

    args.r[0] = 0x8c0fc490;
    args.r[1] = param_1;
    args.r[2] = param_2;
    (void)tc_call(0x8c074bc0, &args);
}
