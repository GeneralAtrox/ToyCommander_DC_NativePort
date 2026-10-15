#include "tc_rt.h"

u32 fn_8c03ff80(s32 param_1)
{
    u32 r5 = 0x8c0d5904u;
    u32 r6 = 0;
    s32 r7 = 4;

    do {
        if ((rd32(r5) & 8u) != 0) {
            if (r6 == (u32)param_1) {
                return r5;
            }
            r6 = r6 + 1;
        }
        r7 = r7 - 1;
        r5 = r5 + 0x26cu;
    } while (r7 > 0);

    return 0;
}
