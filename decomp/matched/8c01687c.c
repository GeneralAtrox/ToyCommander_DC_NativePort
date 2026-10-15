#include "tc_rt.h"

void fn_8c01687c(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r0;

    r0 = rd32(r4 + 0x1b4u);
    if ((r0 & 0x800u) != 0) {
        wr32(r4 + 0x23cu, 0u);
    }
}
