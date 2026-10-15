#include "tc_rt.h"

void fn_8c055104(u32 param_1)
{
    u32 g = 0x8c0a782c;
    u32 r1;
    u32 r2;
    u8 r0;

    r1 = rd32(g + 4);
    r2 = rd32(g);
    wr32(param_1, r2);
    wr32(param_1 + 4, r1);
    r1 = rd32(g + 12);
    r2 = rd32(g + 8);
    wr32(param_1 + 8, r2);
    wr32(param_1 + 12, r1);
    r0 = rd8(param_1);
    r0 = (u8)(r0 | 2);
    wr8(param_1, r0);
}
