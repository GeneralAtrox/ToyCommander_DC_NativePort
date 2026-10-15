#include "tc_rt.h"

void fn_8c034396(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r3;
    u32 r2;

    wr8(param_2, (u8)1);
    wr8(param_2 + 1, (u8)0);
    wr16(param_2 + 2, (u16)0);
    r3 = rd32(param_3);
    r2 = rd32(param_3 + 4);
    wr32(param_2 + 4, r3);
    wr32(param_2 + 8, r2);
    r3 = rd32(param_3 + 8);
    wr32(param_2 + 12, r3);
    wr32(param_2 + 16, param_1);
}
