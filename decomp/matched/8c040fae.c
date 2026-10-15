#include "tc_rt.h"

u32 fn_8c040fae(s32 param_1)
{
    u32 idx = (u32)param_1 - 1u;
    u32 base;

    if ((idx & 0x40000000u) != 0) {
        idx = idx & 0xbfffffffu;
        base = 0x8c0c763cu;
    } else {
        base = 0x8c0c73d8u;
    }

    return rd32(rd32(base + 476u) + (idx << 2));
}
