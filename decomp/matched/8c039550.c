#include "tc_rt.h"

u32 fn_8c039550(u32 param_1, s32 param_2)
{
    u32 flags;
    u32 base;
    u32 off;

    if (param_1 == 0) {
        return 0;
    }
    if (param_2 < 1) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    flags = rd32(param_1);
    if ((flags & 0x80) == 0) {
        return 0;
    }
    base = rd32(param_1 + 0x24);
    off = (u32)(param_2 - 1) << 2;
    return rd32(base + off);
}
