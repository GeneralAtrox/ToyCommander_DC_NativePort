#include "tc_rt.h"

u32 fn_8c04ff32(s32 param_1, u32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = param_2;
    u32 r6;
    u32 r2;

    if (r5 >= rd32(r4 + 4)) {
        return 0;
    }
    r6 = r4 + 8;
    while (r5 != 0) {
        r2 = rd32(r6);
        r6 = r6 + r2;
        r5 = r5 - 1;
    }
    return r6;
}
