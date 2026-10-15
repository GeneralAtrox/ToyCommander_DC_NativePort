#include "tc_rt.h"

void fn_8c077db6(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 r3;
    u32 r5;

    r5 = rd32(p + 0x38u);
    r3 = rd32(p + 0x40u);
    wr32(p + 0x38u, r3);
    wr32(p + 0x40u, r5);

    r3 = rd32(p + 0x44u);
    r5 = rd32(p + 0x3cu);
    wr32(p + 0x3cu, r3);
    wr32(p + 0x44u, r5);
}
