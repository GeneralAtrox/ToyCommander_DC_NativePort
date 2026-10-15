#include "tc_rt.h"

u32 fn_8c01ebe6(s32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r4;

    r0 = (u32)param_1;
    r4 = (u32)param_1;
    if (r0 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 0x1c8u);
    r4 = rd32(r0 + r4);
    r0 = 0x100u;
    r2 = rd32(r4 + r0);
    r2 = rd32(r2);
    if ((s32)r2 < 2) {
        return 0u;
    }
    r0 = 0x258u;
    r0 = rd32(r4 + r0);
    if ((r0 & 0x20u) == 0u) {
        return 0u;
    }
    return 1u;
}
