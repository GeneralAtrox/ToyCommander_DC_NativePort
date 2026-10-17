#include "tc_rt.h"

void fn_8c0990da(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 r3;
    u32 r2;
    u32 r1;

    r3 = rd32(p + 0x4);
    r2 = rd32(r3 + 0x4c);
    wr32(p + 0x10, r2);
    r3 = rd32(p + 0x4);
    r2 = rd32(r3 + 0x64);
    wr32(p + 0x14, r2);
    r3 = rd32(p + 0x4);
    r2 = rd32(r3 + 0x44);
    r1 = rd32(r2 + 0x20);
    wr32(p + 0xc, r1);
}
