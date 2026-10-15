#include "tc_rt.h"

void fn_8c03d844(u32 param_1)
{
    u32 r0;

    r0 = rd32(param_1);
    r0 = r0 | 0x4;
    wr32(param_1, r0);
}
