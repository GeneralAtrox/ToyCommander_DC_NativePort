#include "tc_rt.h"

u32 fn_8c03941c(u32 param_1, s32 param_2)
{
    u32 r0;
    u32 r4;

    r4 = param_1;
    if (r4 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    r0 = rd32(r4);
    if ((r0 & 4u) == 0) {
        return 0;
    }
    r4 = rd32(r4 + 12u);
    r0 = (u32)param_2 - 1u;
    r0 = r0 << 2;
    return rd32(r4 + r0);
}
