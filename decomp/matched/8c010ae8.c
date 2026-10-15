#include "tc_rt.h"

u32 fn_8c010ae8(s32 param_1, s32 param_2)
{
    u32 base;
    u32 p;
    u32 z;

    base = (u32)param_1;

    if ((rd32(base + 0x64) & 0x2) != 0) {
        return 0;
    }

    /* 0x244 from the literal pool, plus the 0x1c folded in from the delay slot of bf/s. */
    p = rd32(base + 0x10c) + 0x244 + 0x1c;
    if ((rd32(base + 0x64) & 0x08000000) != 0) {
        return 0;
    }

    if (rd32(p + 0x18) == 0) {
        return 0;
    }
    if ((s32)rd32(p + 0x14) >= 0x63) {
        return 0;
    }

    z = rd32(p + 0x14) + (u32)param_2;
    wr32(p + 0x14, z);
    if ((s32)z > 0x63) {
        wr32(p + 0x14, 0x63);
    }
    return 1;
}
