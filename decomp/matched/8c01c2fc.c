#include "tc_rt.h"

s32 fn_8c01c2fc(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 ret;

    args.r[0] = param_r4;
    ret = tc_call(0x8c01ca2c, &args);
    return (s32)(0u - ret);
}
