#include "tc_rt.h"

void fn_8c0675a6(s32 param_1, s32 param_2)
{
    u32 base_a;
    u32 base_b;
    TcArgs args = {0};

    base_a = (u32)param_1 * 1556u + 0x8c0fd894u;
    base_b = (u32)param_2 * 1556u + 0x8c0fd8a8u;
    args.r[0] = base_a + 0x14u;
    args.r[1] = base_b;
    args.r[2] = 0x600u;
    tc_call(0x8c04efa8u, &args);
    wr32(base_a, rd32(base_a) | 9u);
}
