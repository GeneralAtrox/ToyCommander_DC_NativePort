#include "tc_rt.h"

u32 fn_8c0212cc(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r0;
    u32 r3;

    if (r4 == 0) {
        return 0;
    }
    if (r4 == 0xFFFFFFFFu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r0 = rd32(rd32(0x8c0c78a0u) + 456u);
    r4 = rd32(r0 + r4);
    r0 = rd32(r4 + 256u);
    r0 = rd32(r0);
    if (r0 != 6u) {
        return 0;
    }
    r4 = rd32(r4 + 268u);
    r3 = rd32(r4 + 208u);
    if (r3 != 0) {
        return 0;
    }
    return 1;
}
