#include "tc_rt.h"

u32 fn_8c01fdcc(s32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r4;

    r4 = (u32)param_1;
    if (r4 == 0) {
        return 0;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1;
    r4 = r4 << 2;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 456u);
    r4 = rd32(r0 + r4);
    r2 = rd32(r4 + 256u);
    r2 = rd32(r2);
    if ((s32)r2 < 7) {
        return 0;
    }
    r4 = rd32(r4 + 264u);
    r0 = rd32(r4 + 276u);
    if ((r0 & 1u) == 0) {
        return 0;
    }
    return 1;
}
