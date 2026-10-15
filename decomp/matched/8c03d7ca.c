#include "tc_rt.h"

void fn_8c03d7ca(s32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;

    r3 = 0x26cu;
    r4 = (u32)param_1 * r3;
    r2 = 0x8c0d5904u;
    r4 = r4 + r2;
    r4 = rd32(r4 + 0x84u);
    r4 = rd32(r4 + 0x10cu);
    r0 = rd32(r4 + 0x240u);
    if (r0 == 0xffffffffu) {
        return;
    }

    r5 = 0x1cu;
    r2 = rd32(r4 + 0x240u);
    r3 = r4 + 0x244u;
    r2 = r2 * r5;
    r2 = r2 + r3;
    r3 = rd32(r2 + 0x10u);
    if ((s32)r3 >= 3) {
        return;
    }

    r3 = rd32(r4 + 0x240u);
    r2 = r4 + 0x244u;
    r5 = r3 * 0x1cu;
    r5 = r5 + r2;
    r3 = rd32(r5 + 0x10u);
    r3 = r3 + 1u;
    wr32(r5 + 0x10u, r3);
}
