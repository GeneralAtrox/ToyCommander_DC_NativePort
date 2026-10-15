#include "tc_rt.h"

s32 fn_8c041014(s32 param_1)
{
    u32 r4;
    u32 r5;
    u32 r0;

    if (param_1 <= 0) {
        return 0;
    }
    r4 = (u32)param_1 - 1u;
    if ((r4 & 0x40000000u) != 0) {
        r5 = 0x8c0c763cu;
        r4 = r4 & 0xbfffffffu;
    } else {
        r5 = 0x8c0c73d8u;
    }
    r0 = r4 * 0x18u;
    r0 = r0 + rd32(r5 + 0x1d0u);
    return (s32)r0;
}
