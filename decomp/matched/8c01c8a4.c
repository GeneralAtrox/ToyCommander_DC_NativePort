#include "tc_rt.h"

s32 fn_8c01c8a4(u32 param_1)
{
    TcArgs args = {0};
    u32 first;
    u32 second;
    u32 third;

    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff0, first);

    args.r[0] = param_1;
    second = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff4, second);

    args.r[0] = param_1;
    third = tc_call(0x8c01ca2c, &args);

    args.r[0] = first;
    args.r[1] = second;
    args.r[2] = third;
    return (s32)tc_call(0x8c021e14, &args);
}
