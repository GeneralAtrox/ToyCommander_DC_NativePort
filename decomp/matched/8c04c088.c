#include "tc_rt.h"

void fn_8c04c088(u32 param_1, u32 param_2)
{
    u32 r5;
    u32 r3;

    r5 = (param_2 & 0xfffffffcu) + 0xfffffff0u;
    wr32(param_1, r5);
    r5 = 0x8c0df1c0u;
    r3 = 1u;
    wr32(param_1 + 4u, r3);
    wr32(param_1 + 8u, 0u);
    r3 = rd32(r5);
    wr32(param_1 + 12u, r3);
    wr32(r5, param_1);
}
