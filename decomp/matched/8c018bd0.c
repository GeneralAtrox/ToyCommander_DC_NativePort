#include "tc_rt.h"

s32 fn_8c018bd0(s32 param_1)
{
    u32 r2 = (u32)param_1 - 1u;
    u32 r4 = r2 << 1;
    u32 g = rd32(0x8c0c78a0u);
    u32 r5 = 0;
    r4 = r4 + r2;
    r4 = r4 << 2;
    r4 = r4 << 2;
    r5 = rd32(g + 0x148u);
    r5 = r5 + r4;
    return (s32)r5;
}
