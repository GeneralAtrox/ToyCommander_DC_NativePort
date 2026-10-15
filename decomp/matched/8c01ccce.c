#include "tc_rt.h"

u32 fn_8c01ccce(s32 param_1)
{
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r1;

    r2 = 0x2c;
    r3 = 0x8c0c73d4;
    r5 = r2 * (u32)param_1;
    r4 = rd32(r3);
    r4 = rd32(r4);
    r4 = r4 + r5;
    r1 = rd32(r4 + 0x20);
    wr32(r4 + 0x18, r1);
    return 1;
}
