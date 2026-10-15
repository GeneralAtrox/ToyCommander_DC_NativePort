#include "tc_rt.h"

u32 fn_8c01f846(s32 param_1, s32 param_2)
{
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
    r4 = r4 - 1u;
    r6 = rd32(0x8c0c78a0u);
    r4 = rd32(rd32(r6 + 456u) + (r4 << 2));
    r2 = rd32(r4 + 256u);
    r2 = rd32(r2);
    if ((s32)r2 < 5) {
        return 0u;
    }
    r4 = rd32(r4 + 268u);
    if ((s32)r5 > 0) {
        r5 = r5 - 1u;
        r5 = rd32(rd32(r6 + 456u) + (r5 << 2));
        r3 = rd32(r4 + 188u);
        return (r3 == r5) ? 1u : 0u;
    }
    r2 = rd32(r4 + 188u);
    return (r2 != 0u) ? 1u : 0u;
}
