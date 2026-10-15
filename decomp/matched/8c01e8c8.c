#include "tc_rt.h"

u32 fn_8c01e8c8(u32 param_r4)
{
    TcArgs args1 = {{0}};
    TcArgs args2 = {{0}};
    u32 r0;

    args1.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args1);

    args2.r[0] = r0;
    (void)tc_call(0x8c022500, &args2);

    return 0;
}
