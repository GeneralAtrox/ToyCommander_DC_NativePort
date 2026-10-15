#include "tc_rt.h"

void fn_8c053f18(s32 param_1)
{
    u32 g = 0x8c0fc3d4u;
    u32 r3;

    r3 = rd32(g);
    wr32((u32)param_1 + 0x70u, r3);
    wr32(g, (u32)param_1);
}
