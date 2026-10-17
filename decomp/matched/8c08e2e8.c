#include "tc_rt.h"

void fn_8c08e2e8(u32 param_1, u32 param_2)
{
    u32 r1;
    u32 r2;
    u32 r3;

    if (param_1 == 0) {
        return;
    }
    r1 = rd32(param_2);
    wr32(param_1, r1);
    r3 = rd32(param_2 + 4);
    wr32(param_1 + 4, r3);
    r2 = rd32(param_2 + 8);
    wr32(param_1 + 8, r2);
    r3 = rd32(param_2 + 12);
    wr32(param_1 + 12, r3);
    r2 = rd32(param_2 + 16);
    wr32(param_1 + 16, r2);
}
