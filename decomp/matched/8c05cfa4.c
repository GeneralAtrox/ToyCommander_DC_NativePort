#include "tc_rt.h"

void fn_8c05cfa4(s32 param_1)
{
    u32 r2 = 0x8c0fcfe8;
    u32 r4 = 0x8c0fcfe4;
    u32 r3 = rd32(r2);
    u32 r1 = rd32(r4);
    u32 r6 = (u32)param_1;
    r6 = r6 * r3;
    r1 = r1 + r6;
    wr32(r4, r1);
}
