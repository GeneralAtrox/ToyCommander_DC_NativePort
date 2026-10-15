#include "tc_rt.h"

void fn_8c055268(u32 param_1)
{
    u32 g = 0x8c0a782cu;
    u32 v0;
    u32 v1;

    v0 = rd32(g);
    v1 = rd32(g + 4);
    wr32(param_1, v0);
    wr32(param_1 + 4, v1);
    v0 = rd32(g + 8);
    v1 = rd32(g + 12);
    wr32(param_1 + 8, v0);
    wr32(param_1 + 12, v1);

    wr8(param_1, (u8)(rd8(param_1) | 0x2));
    wr8(param_1 + 7, (u8)((rd8(param_1 + 7) & 0x1f) | 0xe0));
    wr8(param_1 + 7, (u8)(rd8(param_1 + 7) | 0x4));
    wr8(param_1 + 10, (u8)(rd8(param_1 + 10) | 0x10));
}
