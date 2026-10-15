#include "tc_rt.h"

u32 fn_8c01cace(s32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 ret;
    s32 saved;

    wr32(0x8cffdff8u, (u32)param_1);
    args.r[0] = param_r4;
    args.s[0] = (u32)param_1;
    ret = tc_call(0x8c01ca2c, &args);
    saved = (s32)rd32(0x8cffdff8u);
    return (saved > (s32)ret) ? 0u : 1u;
}
