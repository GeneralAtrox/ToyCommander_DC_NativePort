#include "tc_rt.h"

void fn_8c061028(u32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9)
{
    u32 base = (u32)param_5;

    wr32(base + 0x4, param_6);
    wr32(base + 0x8, param_7);
    wr32(base + 0xc, param_8);
    wr32(base + 0x10, param_9);
    wr32(base + 0x1c, param_1);
    wr32(base + 0x20, param_2);
    wr32(base + 0x24, param_3);
    wr32(base + 0x28, param_4);
}
