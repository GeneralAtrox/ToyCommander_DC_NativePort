#include "tc_rt.h"

void fn_8c054d32(u32 param_1, u32 param_2)
{
    u32 r3;

    wr32(0x8c0a7804, param_1);
    wr32(0x8c0a7808, param_2);
    wr32(0x8c0a7814, 0);
    wr32(0x8c0a7818, 0);
    r3 = rd32(0x8c0a7798);
    if (r3 == 0) {
        wr32(0x8c0a780c, param_1);
        wr32(0x8c0a7810, param_2);
    }
}
