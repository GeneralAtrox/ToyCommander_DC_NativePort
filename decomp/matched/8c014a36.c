#include "tc_rt.h"

void fn_8c014a36(u32 param_1, u32 param_2)
{
    u32 r2;

    wr32(param_1 + 0x4, 0x000001f4);
    r2 = rd32(0x8c0a76c4);
    wr32(param_1 + 0x8, r2);
    wr32(param_1, param_2);
}
