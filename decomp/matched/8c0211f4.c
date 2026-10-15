#include "tc_rt.h"

void fn_8c0211f4(s32 param_1, u32 param_2)
{
    u32 r4;
    u32 r3;

    if (param_1 == 0) {
        return;
    }
    r4 = (u32)param_1;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r4 = rd32(rd32(0x8c0c78a0u) + 456u) + r4;
    r4 = rd32(r4);
    r3 = rd32(r4 + 256u);
    r3 = rd32(r3);
    if ((s32)r3 >= 8) {
        r4 = rd32(r4 + 268u);
        wr32(r4 + 292u, param_2);
    }
}
