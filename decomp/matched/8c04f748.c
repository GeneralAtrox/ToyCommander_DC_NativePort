#include "tc_rt.h"

s32 fn_8c04f748(u32 param_1, s32 param_2)
{
    u32 r4 = param_1;
    u32 r5 = (u32)param_2;
    s32 r6 = 0;

    if (r5 != 0) {
        do {
            u8 r2 = rd8(r4);
            r4 = r4 + 1;
            if (r2 < 0x20) {
                r6 = r6 + 1;
            }
            r5 = r5 - 1;
        } while (r5 != 0);
    }
    return r6;
}
