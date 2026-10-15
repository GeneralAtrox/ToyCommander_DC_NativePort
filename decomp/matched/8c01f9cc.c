#include "tc_rt.h"

void fn_8c01f9cc(s32 param_1)
{
    u32 idx;
    u32 base;
    u32 entry;
    u32 ptr;
    s32 val;

    if (param_1 == 0) {
        return;
    }
    idx = (u32)param_1;
    if (param_1 == -1) {
        idx = rd32(0x8c0a72bc);
    }
    base = rd32(rd32(0x8c0c78a0) + 0x1c8);
    entry = rd32(base + ((idx - 1) << 2));
    ptr = rd32(entry + 0x100);
    val = (s32)rd32(ptr);
    if (val >= 2) {
        wr32(entry + 0x64, rd32(entry + 0x64) & 0xfff7ffff);
        wr32(rd32(entry + 0x10c) + 0x50, 0);
    }
}
