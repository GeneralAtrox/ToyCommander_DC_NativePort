#include "tc_rt.h"

void fn_8c067594(s32 param_1)
{
    u32 r3;
    u32 r1;
    u32 base;

    r3 = 0x00000614u;
    base = 0x8c0fd894u;
    r3 = (u32)param_1 * r3;
    r1 = rd32(base + r3);
    r1 = r1 | 9u;
    wr32(base + r3, r1);
}
