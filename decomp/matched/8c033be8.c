#include "tc_rt.h"

void fn_8c033be8(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r6;
    u32 r7;

    r7 = rd32(0x8c0c78a0u);
    if (rd32(r7 + 0x13cu) == 0u) {
        return;
    }
    if (r4 == 0u) {
        return;
    }
    r5 = rd32(rd32(r7 + 0x1c8u) + ((r4 - 1u) << 2));
    if (rd32(r5 + 0x38cu) == 0u) {
        return;
    }
    r6 = rd32(r5 + 0x38cu);
    r5 = rd32(r7 + 0x130u);
    r7 = 0u;
    while (r5 != 0u) {
        if (rd32(r5 + 0x14u) == r4) {
            r6 = r6 - 1u;
            wr32(r5 + 0xcu, r7);
            if (r6 == 0u) {
                return;
            }
        }
        r5 = rd32(r5 + 0x8u);
    }
}
