#include "tc_rt.h"

void fn_8c058d26(s32 param_1)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;
    u32 r5;
    u32 r2;

    r5 = rd32(base + 0x1cu);
    r2 = rd32(0x8c0fc448u);
    r2 = r2 - r5;
    wr32(0x8c0fc448u, r2);
    args.r[0] = base + 8u;
    args.r[1] = r5;
    (void)tc_call(0x8c06cff0u, &args);
    return;
}
