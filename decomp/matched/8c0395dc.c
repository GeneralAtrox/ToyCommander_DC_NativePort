#include "tc_rt.h"

u32 fn_8c0395dc(u32 param_1, s32 param_2)
{
    u32 r2;

    if (param_1 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    r2 = rd32(param_1);
    if ((r2 & 0x00080000u) == 0) {
        return 0;
    }
    return rd32(rd32(param_1 + 0x34) + ((u32)(param_2 - 1) << 2));
}
