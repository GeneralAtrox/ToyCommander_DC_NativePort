#include "tc_rt.h"

void fn_8c0149ec(u32 param_1, s32 param_2)
{
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r6;

    r5 = (u32)param_2;
    r3 = rd32(param_1 + 8);
    r6 = rd32(0x8c0a76c4) - r3;
    r2 = r5 | r6;
    wr32(param_1, r5);
    if (r2 != 0) {
        r5 = r6 * r5;
        r2 = rd32(param_1 + 4) + r5;
        wr32(param_1 + 4, r2);
        r3 = rd32(0x8c0a76c4);
        wr32(param_1 + 8, r3);
    }
}
