#include "tc_rt.h"

u32 fn_8c01cd54(u32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 ret1;
    u32 base;

    wr32(0x8cffdff8, param_1);
    wr32(0x8cffdff4, (u32)param_2);

    args.r[0] = param_1;
    ret1 = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8c0a72bc);
    args.r[1] = ret1;
    args.r[2] = (u32)param_2;
    args.r[3] = 2;
    (void)tc_call(0x8c042f10, &args);

    base = rd32(rd32(0x8c0c73d4));
    wr32(param_1, rd32(base + (u32)param_2 * 0x2cu + 0x24u));
    return 0;
}
