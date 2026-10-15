#include "tc_rt.h"

void fn_8c04016a(s32 param_1)
{
    TcArgs args = {0};
    u32 base = (u32)param_1 * 0x26cu + 0x8c0d5904u;

    args.r[0] = rd32(base + 0x84u);
    tc_call(0x8c03bc90u, &args);
}
