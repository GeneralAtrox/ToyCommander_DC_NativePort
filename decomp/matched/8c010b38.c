#include "tc_rt.h"

u32 fn_8c010b38(s32 param_1, s32 param_2)
{
    u32 base;
    u32 v;

    if ((rd32((u32)param_1 + 0x64) & 0x2) != 0) {
        return 0;
    }
    base = rd32((u32)param_1 + 0x10c) + 0x244 + 0x38;
    if (rd32(base + 0x18) == 0) {
        return 0;
    }
    if ((s32)rd32(base + 0x14) >= 99) {
        return 0;
    }
    v = rd32(base + 0x14) + (u32)param_2;
    wr32(base + 0x14, v);
    if ((s32)v > 99) {
        wr32(base + 0x14, 99);
    }
    return 1;
}
