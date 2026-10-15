#include "tc_rt.h"

void fn_8c021790(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r3;
    u32 r2;

    r4 = (u32)param_1;
    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 + 0xffffffffu) << 2;
    r2 = rd32(0x8c0c78a0u);
    r2 = rd32(r2 + 456u);
    r4 = rd32(r2 + r4);
    r3 = rd32(r4 + 256u);
    r3 = rd32(r3);
    if ((s32)r3 > 5) {
        if (param_2 == 0) {
            r2 = rd32(r4 + 100u);
            r2 = r2 & 0xff7fffffu;
        } else {
            r2 = rd32(r4 + 100u);
            r2 = r2 | 0x00800000u;
        }
        wr32(r4 + 100u, r2);
    }
}
