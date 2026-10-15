#include "tc_rt.h"

void fn_8c022d2a(s32 param_1)
{
    u32 r3;
    u32 r4;

    r3 = rd32(0x8c0a5a90);
    if ((s32)r3 <= 0) {
        return;
    }
    if (param_1 <= 0) {
        return;
    }
    r4 = (u32)param_1 - 1;
    wr32(0x8c0a5a78, r4);
    wr32(0x8c0a5b54, r4);
}
