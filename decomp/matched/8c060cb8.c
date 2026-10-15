#include "tc_rt.h"

void fn_8c060cb8(u32 param_1, s32 param_2)
{
    u32 r3;
    u32 r2;

    r3 = rd32((u32)param_2 + 0x34);
    r3 = r3 + (u32)param_2;
    wr32(param_1, r3);
    r2 = rd32((u32)param_2 + 0x30);
    wr32(param_1 + 0x4, r2);
}
