#include "tc_rt.h"

void fn_8c01fc18(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;

    r4 = (u32)param_1;
    r5 = (u32)param_2;
    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 456u);
    r4 = rd32(r0 + r4);
    r0 = 256u;
    r3 = rd32(r4 + r0);
    r3 = rd32(r3);
    if ((s32)r3 < 5) {
        return;
    }
    if (r5 == 0) {
        r2 = rd32(r4 + 100u);
        r2 &= 0xfffffffbu;
    } else {
        r2 = rd32(r4 + 100u);
        r2 |= 4u;
    }
    wr32(r4 + 100u, r2);
}
