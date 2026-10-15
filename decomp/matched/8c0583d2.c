#include "tc_rt.h"

void fn_8c0583d2(s32 param_1, u32 param_2)
{
    u32 r14 = sh4_r(14);
    u32 r6 = r14 + 0x20;
    u32 r4 = (u32)param_1;
    u32 r5 = param_2;
    u32 r3;
    u32 r7;

    r3 = rd32(r5);
    r5 += 4;
    r4 += 4;
    r6 -= 4;
    wr32(r6, r3);
    r3 = rd32(r5);
    r5 += 4;
    r6 -= 4;
    wr32(r6, r3);
    r7 = rd32(r5);
    r5 += 4;
    r3 = 0xe0000000u;
    r5 = rd32(r5);
    r6 -= 4;
    wr32(r6, r5);
    r6 -= 4;
    wr32(r6, r7);
    r7 = rd32(r4);
    r4 += 4;
    r5 = rd32(r4);
    r4 += 4;
    r4 = rd32(r4);
    r6 -= 4;
    wr32(r6, r4);
    r6 -= 4;
    wr32(r6, r5);
    r6 -= 4;
    wr32(r6, r7);
    r6 -= 4;
    wr32(r6, r3);
    sh4_set_r(14, r14 + 0x20);
}
