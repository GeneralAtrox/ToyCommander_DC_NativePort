#include "tc_rt.h"

u32 fn_8c01cd3e(u32 param_1, s32 param_2)
{
    u32 r2 = 0x8c0c73d4u;
    u32 r3 = rd32(r2);
    u32 r5;
    u32 r0;

    r3 = rd32(r3);
    r5 = (u32)param_2 * 44u;
    r5 = r5 + r3;
    r0 = rd32(r5 + 0x24u);
    wr32(param_1, r0);
    return 0;
}
