#include "tc_rt.h"

s32 fn_8c0394fc(u32 param_1, s32 param_2)
{
    u32 r0;
    u32 r4 = param_1;
    s32 r5 = param_2;

    if (r4 == 0) {
        return 0;
    }
    if (r5 < 1) {
        return 0;
    }
    if (r5 > 3) {
        return 0;
    }
    r0 = rd32(r4);
    if ((r0 & 0x20) == 0) {
        return 0;
    }
    r5 = r5 - 1;
    r4 = rd32(r4 + 0x1c);
    r5 = (s32)((u32)r5 << 3);
    r4 = r4 + (u32)r5;
    return (s32)r4;
}
