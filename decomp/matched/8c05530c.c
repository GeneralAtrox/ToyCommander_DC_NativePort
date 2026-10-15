#include "tc_rt.h"

void fn_8c05530c(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;
    u8 flags;

    args.r[0] = (u32)param_1;
    args.r[1] = param_r5;
    tc_call(0x8c0551b2, &args);

    flags = rd8(base + 7);
    wr8(base + 7, (u8)(flags | 0x4));

    flags = rd8(base + 10);
    wr8(base + 10, (u8)(flags | 0x10));

    flags = rd8(base + 10);
    wr8(base + 10, (u8)(flags & 0xf7));
}
