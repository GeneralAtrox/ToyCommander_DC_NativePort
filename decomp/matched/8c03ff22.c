#include "tc_rt.h"

u32 fn_8c03ff22(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5 = 0x8c0d5904u;
    s32 r6 = 4;
    u32 r7 = 0xbu;
    u32 r3;
    u32 r1;

    for (;;) {
        r3 = rd32(r5);
        if ((r7 & r3) != 0) {
            r1 = rd32(r5 + 0x84u);
            if (r1 == r4) {
                r4 = rd32(r4 + 0x10cu);
                return rd32(r4 + 0x240u);
            }
        }
        r5 += 0x26cu;
        r6 = r6 - 1;
        if (r6 <= 0) {
            break;
        }
    }
    return 0xffffffffu;
}
