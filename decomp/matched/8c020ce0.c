#include "tc_rt.h"

void fn_8c020ce0(s32 param_r4, f32 param_fr4)
{
    u32 r4;
    u32 base;
    u32 table;
    u32 entry;
    u32 obj;
    s32 flag;
    f32 scale;

    if (param_r4 == 0) {
        return;
    }
    r4 = (u32)param_r4;
    if (param_r4 == -1) {
        r4 = rd32(0x8c0a72bc);
    }
    base = rd32(0x8c0c78a0);
    table = rd32(base + 456);
    entry = rd32(table + ((r4 - 1) << 2));
    flag = (s32)rd32(rd32(entry + 256));
    if (flag < 7) {
        return;
    }
    obj = rd32(entry + 268);
    scale = rdf32(0x8c020dd0);
    wrf32(obj + 228, param_fr4 * scale);
}
