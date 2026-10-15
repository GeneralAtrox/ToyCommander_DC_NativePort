#include "tc_rt.h"

void fn_8c021a88(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r0;
    u32 r2;
    u32 r3;

    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r3 = 0x8c0a72bcu;
        r4 = rd32(r3);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r2 = 0x8c0c78a0u;
    r0 = rd32(r2);
    r0 = rd32(r0 + 456u);
    r4 = rd32(r0 + r4);
    r0 = 256u;
    r3 = rd32(r4 + r0);
    r3 = rd32(r3);
    if ((s32)r3 < 10) {
        return;
    }
    if (r5 == 0) {
        r0 = 100u;
        r2 = rd32(r4 + r0);
        r2 = r2 & 0xefffffffu;
    } else {
        r0 = 100u;
        r3 = 0x10000000u;
        r2 = rd32(r4 + r0);
        r2 = r2 | r3;
    }
    wr32(r4 + r0, r2);
}
