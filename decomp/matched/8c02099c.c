#include "tc_rt.h"

void fn_8c02099c(s32 param_1, u32 param_2)
{
    u32 r0;
    u32 r3;
    u32 r4;

    if (param_1 == 0) {
        return;
    }
    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 456u);
    r4 = rd32(r0 + r4);
    r0 = 256u;
    r3 = rd32(r4 + r0);
    r3 = rd32(r3);
    if ((s32)r3 >= 7) {
        r0 = 268u;
        r4 = rd32(r4 + r0);
        r0 = r0 + 8u;
        wr32(r4 + r0, param_2);
    }
}
