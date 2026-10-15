#include "tc_rt.h"

void fn_8c05523c(u32 param_1)
{
    u32 r13;
    u32 r3;
    u32 r1;
    u32 r2;
    u8 r0;

    r13 = param_1;
    r3 = 0x8c0a782cu;
    r1 = rd32(r3 + 0x4);
    r2 = rd32(r3);
    wr32(r13, r2);
    wr32(r13 + 0x4, r1);
    r1 = rd32(r3 + 0xc);
    r2 = rd32(r3 + 0x8);
    wr32(r13 + 0x8, r2);
    wr32(r13 + 0xc, r1);
    r0 = rd8(r13);
    r0 = (u8)(r0 | 0x2);
    wr8(r13, r0);
    r0 = rd8(param_1 + 0x7);
    r0 = (u8)(r0 | 0x4);
    wr8(param_1 + 0x7, r0);
    r0 = rd8(param_1 + 0xa);
    r0 = (u8)(r0 | 0x10);
    wr8(param_1 + 0xa, r0);
}
