#include "tc_rt.h"

u32 fn_8c01da00(u32 param_1)
{
    TcArgs args = {0};
    u32 a;
    u32 b;

    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    a = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, a);

    args.r[0] = param_1;
    b = tc_call(0x8c01ca2c, &args);

    args.r[0] = a;
    args.r[1] = b;
    (void)tc_call(0x8c01fc5e, &args);
    return 0;
}
