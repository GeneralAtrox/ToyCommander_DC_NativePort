#include "tc_rt.h"

void fn_8c08e2b8(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r1;
    u32 r2;
    u32 r3;

    if (param_3 == 0) {
        return;
    }
    r2 = rd32(param_1);
    r3 = rd32(param_2);
    r2 = r2 | r3;
    wr32(param_3, r2);
    r1 = rd32(param_1 + 0x4);
    r3 = rd32(param_2 + 0x4);
    r1 = r1 | r3;
    wr32(param_3 + 0x4, r1);
    r2 = rd32(param_1 + 0x8);
    r3 = rd32(param_2 + 0x8);
    r2 = r2 | r3;
    wr32(param_3 + 0x8, r2);
    r3 = rd32(param_2 + 0xc);
    r1 = rd32(param_1 + 0xc);
    r1 = r1 | r3;
    wr32(param_3 + 0xc, r1);
    r2 = rd32(param_1 + 0x10);
    r3 = rd32(param_2 + 0x10);
    r2 = r2 | r3;
    wr32(param_3 + 0x10, r2);
}
