#include "tc_rt.h"

u32 fn_8c020654(s32 param_1)
{
    u32 r4;
    u32 r0;
    s32 r3;

    if (param_1 == 0) {
        return 0;
    }
    r4 = (u32)param_1;
    if (r4 == 0xFFFFFFFFu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r0 = rd32(rd32(0x8c0c78a0u) + 456u);
    r4 = rd32(r0 + r4);
    r3 = (s32)rd32(rd32(r4 + 256u));
    if (r3 < 2) {
        return 0;
    }
    r0 = rd32(r4 + 600u);
    if ((r0 & 1u) == 0) {
        return 0;
    }
    return rd32(r4 + 608u);
}
