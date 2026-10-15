#include "tc_rt.h"

u32 fn_8c040ff2(s32 param_1)
{
    u32 r4;
    u32 r5;
    u32 r3;

    r4 = (u32)param_1 - 1u;
    if ((r4 & 0x40000000u) == 0) {
        r5 = 0x8c0c73d8u;
    } else {
        r4 = r4 & 0xbfffffffu;
        r5 = 0x8c0c763cu;
    }
    r3 = rd32(r5 + 0x1e4u);
    return rd32(r3 + (r4 << 2));
}
