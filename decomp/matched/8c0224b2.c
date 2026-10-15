#include "tc_rt.h"

void fn_8c0224b2(u32 param_1)
{
    u32 r5 = 0x8c0c78a0;
    u32 r3;

    r3 = rd32(r5);
    wr32(r3 + 0x74, param_1);
    r3 = rd32(r5);
    wr32(r3 + 0x7c, 0);
}
