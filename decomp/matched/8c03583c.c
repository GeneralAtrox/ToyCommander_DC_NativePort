#include "tc_rt.h"

void fn_8c03583c(s32 param_1)
{
    u32 base;
    u32 r2;
    u32 r3;
    u32 r5;

    base = (u32)param_1;
    if ((rd32(base + 100u) & 0x20u) != 0u) {
        r5 = rd32(base + 264u);
        r3 = rd32(base + 600u);
        if ((r3 & 4u) == 0u) {
            r2 = rd32(r5 + 276u);
            r2 = r2 & 0xfffffffbu;
            wr32(r5 + 276u, r2);
        } else {
            r3 = rd32(r5 + 276u);
            r3 = r3 | 4u;
            wr32(r5 + 276u, r3);
        }
    }
}
