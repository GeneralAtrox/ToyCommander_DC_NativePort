#include "tc_rt.h"

u32 fn_8c01ad90(s32 param_1)
{
    u32 r4;

    r4 = rd32((u32)param_1 + 0x28u);
    if ((r4 & 0x80000000u) == 0u) {
        return 2u;
    }
    r4 = r4 & 0x7fffffffu;
    if (r4 != 0u) {
        return 1u;
    }
    return 0u;
}
