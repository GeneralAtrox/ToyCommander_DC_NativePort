#include "tc_rt.h"

void fn_8c06f26a(s32 param_1, u32 param_2, u32 param_r6)
{
    u32 base = (u32)param_1;
    u32 r2;
    TcArgs args = {0};

    wr32(base + 0x5c, param_2);
    wr32(base + 0x930, 0);
    r2 = rd32(param_2);
    wr32(base + 0x38, r2);
    wr32(base + 0x3c, r2);

    args.r[0] = base;
    args.r[1] = 0;
    args.r[2] = param_r6;
    (void)tc_call(0x8c06f2b8u, &args);
}
