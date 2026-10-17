#include "tc_rt.h"

void fn_8c08e4ba(s32 param_1)
{
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;

    r4 = (u32)param_1;
    if (r4 == 0) {
        return;
    }
    r3 = 0x7fffffffu;
    r1 = 0u;
    r2 = rd32(r4 + 0x38u);
    r2 = r2 & r3;
    wr32(r4 + 0x38u, r2);
    wr32(r4 + 0x4u, r1);
}
