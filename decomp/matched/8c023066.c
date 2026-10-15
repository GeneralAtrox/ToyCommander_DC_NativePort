#include "tc_rt.h"

u32 fn_8c023066(s32 param_1)
{
    u32 r0;

    if (param_1 < 1) {
        return 0;
    }
    if (param_1 > 10) {
        return 0;
    }
    r0 = (u32)param_1 << 2;
    r0 = r0 + (u32)param_1;
    r0 = r0 << 2;
    r0 = rd32(0x8c0cbe48u + r0);
    return r0;
}
