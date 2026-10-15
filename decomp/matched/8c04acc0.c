#include "tc_rt.h"

u32 fn_8c04acc0(u32 param_1)
{
    u32 r5;
    u32 r3;

    if (param_1 == 0xffffffffu) {
        return 0xffffffffu;
    }
    r5 = param_1 & 0xffu;
    r3 = rd32(0x8c0da2b4u + (r5 << 2));
    if (r3 == param_1) {
        return r5;
    }
    return 0xffffffffu;
}
