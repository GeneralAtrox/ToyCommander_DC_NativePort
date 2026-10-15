#include "tc_rt.h"

u32 fn_8c010a58(s32 param_1)
{
    u32 base;
    u32 obj;
    u32 cnt;

    base = (u32)param_1;
    if ((rd32(base + 0x64) & 0x2) != 0) {
        return 0;
    }
    obj = rd32(base + 0x10c) + 0x244;
    if (rd32(obj + 0x18) == 0) {
        return 0;
    }
    if ((s32)rd32(obj + 0x10) >= 3) {
        return 0;
    }
    cnt = rd32(obj + 0x10);
    wr32(obj + 0x10, cnt + 1);
    return 1;
}
