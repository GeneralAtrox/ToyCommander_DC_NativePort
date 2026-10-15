#include "tc_rt.h"

void fn_8c0550c8(u32 param_1)
{
    u32 r3 = 0x8c0a782c;
    u32 r2 = rd32(r3);
    u32 r1 = rd32(r3 + 4);
    wr32(param_1, r2);
    wr32(param_1 + 4, r1);
    r2 = rd32(r3 + 8);
    r1 = rd32(r3 + 12);
    wr32(param_1 + 8, r2);
    wr32(param_1 + 12, r1);
}
