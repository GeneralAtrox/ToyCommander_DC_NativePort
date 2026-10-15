#include "tc_rt.h"

u32 fn_8c01f89c(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;

    r4 = (u32)param_1;
    r5 = (u32)param_2;

    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }

    r4 = (r4 - 1u) << 2;
    r6 = rd32(0x8c0c78a0u);
    r0 = rd32(r6 + 456u);
    r4 = rd32(r0 + r4);
    r2 = rd32(r4 + 256u);
    r2 = rd32(r2);
    if ((s32)r2 < 5) {
        return 0;
    }

    r4 = rd32(r4 + 268u);

    if ((s32)r5 <= 0) {
        r2 = rd32(r4 + 188u);
        if (r2 == 0u) {
            return 0;
        }
        return 1;
    }

    r5 = (r5 - 1u) << 2;
    r0 = rd32(r6 + 456u);
    r5 = rd32(r0 + r5);
    r3 = rd32(r4 + 188u);
    if (r3 != r5) {
        return 0;
    }
    return 1;
}
