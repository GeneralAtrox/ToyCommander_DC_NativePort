#include "tc_rt.h"

void fn_8c05514c(u32 param_1, s32 param_2)
{
    u32 global = 0x8c0a782c;
    u32 r1;
    u32 r2;
    u8 flags;

    r1 = rd32(global + 0x4);
    r2 = rd32(global);
    wr32(param_1, r2);
    wr32(param_1 + 0x4, r1);
    r1 = rd32(global + 0xc);
    r2 = rd32(global + 0x8);
    wr32(param_1 + 0x8, r2);
    wr32(param_1 + 0xc, r1);

    flags = rd8(param_1);
    flags = (u8)(flags | 0x4);
    wr8(param_1, flags);
    flags = rd8(param_1);
    flags = (u8)(flags | 0x8);
    wr8(param_1, flags);

    if (param_2 != 0) {
        wr32(param_1 + 0xc, (u32)param_2);
    }
}
