#include "tc_rt.h"

s32 fn_8c0104fe(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r2;
    u32 r1;

    r5 = rd32(r4 + 0x108u);
    r2 = rd32(r4 + 0x64u);
    if ((r2 & 0x2000u) != 0) {
        r5 = rd32(r5 + 0x38u);
        return (s32)r5;
    }
    r1 = rd32(r4 + 0x64u);
    if ((r1 & 0x1000u) != 0) {
        r5 = rd32(r5 + 0x38u);
        return (s32)r5;
    }
    if ((r1 & 0x800u) == 0) {
        return 0;
    }
    r5 = rd32(r5 + 0x38u);
    r4 = rd32(r5 + 0x44u);
    return (s32)(r4 + 8u);
}
