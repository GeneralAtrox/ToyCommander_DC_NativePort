#include "tc_rt.h"

s32 fn_8c0396c8(u32 param_1, s32 param_2)
{
    u32 r4 = param_1;
    s32 r5 = param_2;
    u32 flags;

    if (r4 == 0) {
        return 0;
    }
    if (r5 < 1) {
        return 0;
    }
    if (r5 > 3) {
        return 0;
    }
    flags = rd32(r4);
    if ((flags & 0x00010000u) == 0) {
        return 0;
    }
    r5 = r5 - 1;
    r4 = rd32(r4 + 0x50) + ((u32)r5 << 3);
    return (s32)r4;
}
