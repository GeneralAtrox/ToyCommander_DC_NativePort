#include "tc_rt.h"

u32 fn_8c014e38(s32 param_1)
{
    u32 r0;

    if (param_1 == 0) {
        r0 = 0;
        return r0;
    }
    r0 = rd32((u32)param_1 + 0x34);
    return r0;
}
