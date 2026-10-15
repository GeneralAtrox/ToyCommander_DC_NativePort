#include "tc_rt.h"

void fn_8c0362c4(s32 param_1)
{
    TcArgs args = {0};
    u32 base;
    u32 result;

    base = rd32((u32)param_1 + 268u);

    args.r[0] = (u32)param_1;
    result = tc_call(0x8c03b266u, &args);
    wr32(base + 532u, result);

    result = tc_call(0x8c03b4bcu, &args);
    wr32(base + 536u, result);
}
