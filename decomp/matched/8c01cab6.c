#include "tc_rt.h"

u32 fn_8c01cab6(s32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;
    u32 r0;
    s32 r2;

    wr32(sp - 8u, (u32)param_1);
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    r0 = tc_call(0x8c01ca2cu, &args);
    r2 = (s32)rd32(sp - 8u);
    return (u32)(r2 < (s32)r0);
}
