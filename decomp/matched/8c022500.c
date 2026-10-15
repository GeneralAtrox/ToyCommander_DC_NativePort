#include "tc_rt.h"

void fn_8c022500(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r3;
    u32 r5;

    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r5 = rd32(0x8c0c78a0u);
    r4 = (r4 - 1u) << 2;
    r4 = rd32(rd32(r5 + 456u) + r4);
    r3 = rd32(rd32(r4 + 256u));
    if ((s32)r3 >= 2) {
        r4 = rd32(r4 + 264u);
        wr32(r5 + 0x7cu, r4 + 0x24u);
    }
}
