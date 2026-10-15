#include "tc_rt.h"

void fn_8c03d09e(s32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;

    r0 = 0x8cu;
    r4 = (u32)param_1 + 0x54u;
    r3 = 0x8c03d098u;
    r2 = 0u;
    wr32(r4 + r0, r3);
    r0 = r0 + 4u;
    wr32(r4 + r0, r2);
}
