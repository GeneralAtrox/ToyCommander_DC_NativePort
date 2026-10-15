#include "tc_rt.h"

u32 fn_8c0204fc(s32 param_1)
{
    u32 r4;
    u32 base;
    u32 iVar1;
    u32 r2;

    if (param_1 == 0) {
        return 0;
    }
    r4 = (u32)param_1;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bc);
    }
    base = rd32(rd32(0x8c0c78a0) + 0x1c8);
    iVar1 = rd32(base + ((r4 - 1) << 2));
    r2 = rd32(rd32(iVar1 + 0x100));
    if ((s32)r2 < 7) {
        return 0;
    }
    if ((rd32(iVar1 + 0x64) & 0x200) == 0) {
        return 0;
    }
    return 1;
}
