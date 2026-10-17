#include "tc_rt.h"

u32 fn_8c08df82(s32 param_1, u32 param_2)
{
    u32 r0;
    u32 r4;

    r0 = 0x8c0af814u;
    r4 = (u32)param_1 << 2;
    wr32(r0 + r4, param_2);
    r0 = 0;
    return r0;
}
