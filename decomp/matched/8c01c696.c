#include "tc_rt.h"

s32 fn_8c01c696(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    TcArgs tail = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    tail.r[0] = r0;
    return (s32)tc_call(0x8c01fe84, &tail);
}
