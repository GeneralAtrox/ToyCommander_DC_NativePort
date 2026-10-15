#include "tc_rt.h"

u32 fn_8c0395b0(u32 param_1, s32 param_2)
{
    u32 r2;
    u32 r4 = param_1;

    if (r4 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    r2 = rd32(r4);
    if ((r2 & 0x200u) == 0) {
        return 0;
    }
    r4 = rd32(r4 + 0x2cu);
    return rd32(r4 + ((u32)(param_2 - 1) << 2));
}
