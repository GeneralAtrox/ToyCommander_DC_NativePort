#include "tc_rt.h"

u32 fn_8c010c4c(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 flags;
    u32 ptr;
    s32 lo;
    s32 hi;

    flags = rd32(base + 100);
    if ((flags & 2) != 0) {
        return 0;
    }

    ptr = rd32(base + 268);
    hi = (s32)rd32(ptr + 252);
    lo = (s32)rd32(ptr + 256);
    if (lo >= hi) {
        return 0;
    }

    wr32(ptr + 256, rd32(ptr + 252));
    return 1;
}
