#include "tc_rt.h"

u32 fn_8c03ffd8(s32 param_1)
{
    u32 r5 = 0x8c0d5904u;
    u32 r6 = 4;
    u32 r7 = 0xb;
    u32 r3;
    u32 r1;

    for (;;) {
        r3 = rd32(r5);
        if ((r7 & r3) != 0) {
            r1 = rd32(r5 + 0x84);
            if ((u32)param_1 == r1) {
                return r5;
            }
        }
        r6 = r6 - 1;
        r5 = r5 + 0x26c;
        if (!((s32)r6 > 0)) {
            break;
        }
    }
    return 0;
}
