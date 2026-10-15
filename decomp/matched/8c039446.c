#include "tc_rt.h"

s32 fn_8c039446(u32 param_1, s32 param_2)
{
    u32 r4 = param_1;
    u32 r5;
    u32 r3;
    u32 r0;

    if (r4 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    r0 = rd32(r4);
    if ((r0 & 8) == 0) {
        return 0;
    }
    r5 = (u32)param_2 - 1u;
    r4 = rd32(r4 + 0x10);
    r3 = r5;
    r5 = r5 << 1;
    r5 = r5 + r3;
    r5 = r5 << 2;
    r4 = r4 + r5;
    return (s32)r4;
}
