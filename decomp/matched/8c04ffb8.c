#include "tc_rt.h"

s32 fn_8c04ffb8(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r7 = 0;
    u32 r3 = rd32(r4 + 4);
    u32 r2 = r7;
    u32 r5 = r4 + 8;
    u32 r6 = 0;
    u32 r0;

    if (r2 >= r3) {
        return (s32)r7;
    }

    do {
        r3 = rd32(r5);
        r6 = r6 + 1;
        r0 = rd32(r5 + 4);
        r3 = (r3 >> 2) << 2;
        r5 = r5 + r3;
        r3 = rd32(r4 + 4);
        r7 = r7 + r0;
    } while (r6 < r3);

    return (s32)r7;
}
