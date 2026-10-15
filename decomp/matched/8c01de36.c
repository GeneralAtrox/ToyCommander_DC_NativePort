#include "tc_rt.h"

u32 fn_8c01de36(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    args.r[0] = r0;
    (void)tc_call(0x8c022a96, &args);

    return 0;
}
