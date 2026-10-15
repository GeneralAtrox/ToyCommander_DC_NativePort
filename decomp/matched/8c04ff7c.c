#include "tc_rt.h"

s32 fn_8c04ff7c(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r6 = 0;
    u32 r7;
    u32 r13 = 8;
    u32 r2;
    u32 r3;

    r3 = rd32(r4 + 4);
    r2 = r6;
    r5 = r4 + 8;
    if (r2 < r3) {
        do {
            r7 = rd32(r5);
            r6 = r6 + 1;
            r2 = rd32(r4 + 4);
            r13 = r13 + r7;
            r7 = (r7 >> 2) << 2;
            r5 = r5 + r7;
        } while (r6 < r2);
    }
    return (s32)r13;
}
