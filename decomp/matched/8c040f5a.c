#include "tc_rt.h"

u32 fn_8c040f5a(s32 param_1)
{
    u32 r3;
    u32 r4;
    u32 r5;

    r4 = (u32)param_1 - 1u;
    if ((r4 & 0x40000000u) != 0u) {
        r5 = 0x8c0c763cu;
        r4 = r4 & 0xbfffffffu;
    } else {
        r5 = 0x8c0c73d8u;
    }
    r3 = rd32(r5 + 480u);
    return rd32(r3 + (r4 << 2));
}
