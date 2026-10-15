#include "tc_rt.h"

void fn_8c03c854(s32 param_1)
{
    u32 r0;
    u32 r4;

    r0 = 0x8cu;
    r4 = (u32)param_1 + 0x54u;
    wr32(r4 + r0, 0x8c03c822u);
    r0 += 4u;
    wr32(r4 + r0, 0u);
}
