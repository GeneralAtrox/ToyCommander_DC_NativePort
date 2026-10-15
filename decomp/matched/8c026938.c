#include "tc_rt.h"

void fn_8c026938(s32 param_1, u32 param_2)
{
    u32 r3;
    u32 r4;
    u32 r1;
    u32 r0;

    r3 = 0x8c0c78a0u;
    r4 = (u32)param_1 - 1u;
    r1 = 0x000001c8u;
    r4 = r4 << 2;
    r0 = rd32(r3);
    r0 = rd32(r0 + r1);
    r4 = rd32(r0 + r4);
    r0 = 0x00000104u;
    wr32(r4 + r0, param_2);
}
