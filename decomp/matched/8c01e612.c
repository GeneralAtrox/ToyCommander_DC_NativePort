#include "tc_rt.h"

u32 fn_8c01e612(u32 param_1)
{
    TcArgs args = {{0}};
    u32 first;
    u32 second;

    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, first);
    args.r[0] = param_1;
    second = tc_call(0x8c01ca2c, &args);
    args.r[0] = first;
    args.r[1] = second;
    (void)tc_call(0x8c023e14, &args);
    return 0;
}
