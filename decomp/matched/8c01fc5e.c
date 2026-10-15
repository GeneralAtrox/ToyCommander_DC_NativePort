#include "tc_rt.h"

void fn_8c01fc5e(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 base;
    u32 obj;
    u32 ptr;
    u32 r2;

    r4 = (u32)param_1;
    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    base = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    obj = rd32(base + ((r4 - 1u) << 2));
    ptr = rd32(obj + 0x100u);
    if ((s32)rd32(ptr) < 5) {
        return;
    }
    if (param_2 == 0) {
        r2 = rd32(obj + 0x64u) & 0xfffffff7u;
    } else {
        r2 = rd32(obj + 0x64u) | 0x8u;
    }
    wr32(obj + 0x64u, r2);
}
