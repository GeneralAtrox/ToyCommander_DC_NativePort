#include "tc_rt.h"

void fn_8c04a7c6(s32 param_1, u32 param_2)
{
    u32 base;
    u32 idx;

    base = 0x8c0d99a8u;
    idx = (u32)param_1 * 0x24u;
    wr32(base + idx + 0x10u, param_2);
    wr32(base + idx + 0x14u, param_2);
}
