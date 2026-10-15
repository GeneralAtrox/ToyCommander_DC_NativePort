#include "tc_rt.h"

void fn_8c0551e2(u32 param_1)
{
    u32 g = 0x8c0a782c;
    u32 r0;
    u32 r1;

    r0 = rd32(g + 4);
    r1 = rd32(g);
    wr32(param_1, r1);
    wr32(param_1 + 4, r0);
    r0 = rd32(g + 12);
    r1 = rd32(g + 8);
    wr32(param_1 + 8, r1);
    wr32(param_1 + 12, r0);
    wr8(param_1 + 7, (u8)(rd8(param_1 + 7) | 0x4));
    wr8(param_1 + 10, (u8)(rd8(param_1 + 10) | 0x10));
}
