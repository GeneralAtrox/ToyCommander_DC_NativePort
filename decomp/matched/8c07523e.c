#include "tc_rt.h"

void fn_8c07523e(u32 param_1, u32 param_2)
{
    u32 r3;
    u32 r2;

    r3 = rd32(param_2);
    r2 = rd32(param_2 + 0x4);
    wr32(param_1, r3);
    wr32(param_1 + 0x4, r2);
}
