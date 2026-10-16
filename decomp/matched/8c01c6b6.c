#include "tc_rt.h"

s32 fn_8c01c6b6(u32 param_r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8c0a72bc);
    args.r[1] = r0;
    return (s32)tc_call(0x8c0200a2, &args);
}
