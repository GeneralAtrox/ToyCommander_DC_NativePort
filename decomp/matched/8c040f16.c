#include "tc_rt.h"

s32 fn_8c040f16(s32 param_1)
{
    u32 r3;
    u32 r4;
    u32 r5;

    r4 = (u32)param_1 - 1u;
    if ((r4 & 0x40000000u) == 0) {
        r5 = 0x8c0c73d8u;
    } else {
        r5 = 0x8c0c763cu;
        r4 = r4 & 0xbfffffffu;
    }
    r3 = rd32(r5 + 468u);
    return (s32)(0x34u * r4 + r3);
}
