#include "tc_rt.h"

void fn_8c021826(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 base;
    u32 table;
    u32 entry;
    u32 other;
    u32 t;

    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    base = rd32(0x8c0c78a0u);
    table = rd32(base + 456u);
    entry = rd32(table + ((r4 - 1u) << 2));
    if ((s32)rd32(rd32(entry + 256u)) < 7) {
        return;
    }
    if (r5 == 0) {
        t = rd32(entry + 100u);
        if ((t & 0x02000000u) == 0) {
            return;
        }
        wr32(entry + 160u, 0u);
        t = rd32(entry + 100u);
        t = t & 0xfdffffffu;
        wr32(entry + 100u, t);
        return;
    }
    table = rd32(base + 456u);
    other = rd32(table + ((r5 - 1u) << 2));
    if ((s32)rd32(rd32(other + 256u)) < 2) {
        return;
    }
    wr32(entry + 160u, other);
    t = rd32(entry + 100u);
    t = t | 0x02000000u;
    wr32(entry + 100u, t);
}
