#include "tc_rt.h"

u32 fn_8c039526(u32 param_1, s32 param_2)
{
    u32 r0;
    u32 r4;

    if (param_1 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    r0 = rd32(param_1);
    if ((r0 & 0x40) == 0) {
        return 0;
    }
    r4 = rd32(param_1 + 0x20);
    r0 = (u32)param_2 - 1;
    r0 = r0 << 2;
    return rd32(r4 + r0);
}
