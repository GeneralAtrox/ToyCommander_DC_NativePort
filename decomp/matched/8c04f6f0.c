#include "tc_rt.h"

void fn_8c04f6f0(u32 param_1, u32 param_2)
{
    u32 r3;
    u32 r6;

    r3 = rd32(param_2);
    r6 = rd32(param_1);
    wr32(param_1, r3);
    wr32(param_2, r6);
}
