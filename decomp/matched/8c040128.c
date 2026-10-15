#include "tc_rt.h"

void fn_8c040128(s32 param_1)
{
    TcArgs args = {0};
    u32 base = 0x8c0d5904u + (u32)param_1 * 620u;

    args.r[0] = rd32(base + 132u);
    args.r[1] = rd32(base + 140u);
    (void)tc_call(0x8c03baf2u, &args);
}
