#include "tc_rt.h"

u32 fn_8c01d324(u32 param_1)
{
    TcArgs args = {0};
    u32 first;
    u32 second;

    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, first);
    args.r[0] = rd32(0x8cffdff4);
    second = tc_call(0x8c01ca2c, &args);
    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = second;
    tc_call(0x8c022344, &args);
    return 0;
}
