#include "tc_rt.h"

u32 fn_8c039774(u32 param_1, s32 param_2)
{
    u32 p;

    if (param_1 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    if ((rd32(param_1) & 0x8000u) == 0) {
        return 0;
    }
    p = rd32(param_1 + 0x4c);
    return rd32(p + (((u32)param_2 - 1u) << 2));
}
