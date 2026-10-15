#include "tc_rt.h"

void fn_8c05518e(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 addr;

    args.r[0] = (u32)param_1;
    args.r[1] = param_r5;
    tc_call(0x8c05514c, &args);

    addr = (u32)param_1 + 7;
    wr8(addr, (u8)((rd8(addr) & 0x1f) | 0xe0));

    addr = (u32)param_1 + 9;
    wr8(addr, (u8)(rd8(addr) & 0x9f));
}
