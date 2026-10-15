#include "tc_rt.h"

void fn_8c014b96(u32 param_1, s32 param_2)
{
    u32 r2;

    wr32(param_1, 500);
    r2 = rd32(0x8c0a76c4);
    wr32(param_1 + 4, r2);
    wr32(param_1 + 8, (u32)param_2);
}
