#include "tc_rt.h"

u32 fn_8c01d62c(u32 param_1)
{
    TcArgs args = {0};
    u32 v1;
    u32 v2;
    u32 v3;

    args.r[0] = param_1;
    v1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff0, v1);

    args.r[0] = param_1;
    v2 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff4, v2);

    args.r[0] = param_1;
    v3 = tc_call(0x8c01ca2c, &args);

    args.r[0] = v1;
    args.r[1] = v2;
    args.r[2] = v3;
    (void)tc_call(0x8c01eb3c, &args);
    return 0;
}
