#include "tc_rt.h"

void fn_8c021896(s32 param_1, s32 param_2)
{
    u32 idx = (u32)param_1;
    u32 idx2 = (u32)param_2;
    u32 table;
    u32 obj;
    u32 ent;
    u32 flags;

    if (idx == 0) {
        return;
    }
    if (idx == 0xffffffffu) {
        idx = rd32(0x8c0a72bcu);
    }
    table = rd32(0x8c0c78a0u);
    obj = rd32(rd32(table + 0x1c8u) + (idx - 1u) * 4u);
    if ((s32)rd32(rd32(obj + 0x100u)) < 7) {
        return;
    }
    if (idx2 == 0) {
        flags = rd32(obj + 0x64u);
        if ((flags & 0x04000000u) == 0) {
            return;
        }
        wr32(obj + 0x9cu, 0u);
        flags = rd32(obj + 0x64u);
        wr32(obj + 0x64u, flags & 0xfbffffffu);
        return;
    }
    ent = rd32(rd32(table + 0x1c8u) + (idx2 - 1u) * 4u);
    if ((s32)rd32(rd32(ent + 0x100u)) < 2) {
        return;
    }
    wr32(obj + 0x9cu, ent);
    flags = rd32(obj + 0x64u);
    wr32(obj + 0x64u, flags | 0x04000000u);
}
