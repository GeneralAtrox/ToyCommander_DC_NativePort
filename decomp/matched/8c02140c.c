#include "tc_rt.h"

u32 fn_8c02140c(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 table;
    u32 node;
    u32 val;
    u32 r3;
    u32 w;

    if (p == 0xffffffffu) {
        p = rd32(0x8c0a72bcu);
    }
    table = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    node = rd32(table + (p - 1u) * 4u);
    val = rd32(rd32(node + 0x100u));
    if ((s32)val < 5) {
        return 0;
    }
    node = rd32(node + 0x10cu);
    r3 = rd32(node + 0xb8u);
    if (r3 != 0) {
        return rd32(r3 + 0x84u);
    }
    w = rd32(node + 0xbcu);
    if (w == 0) {
        return 0;
    }
    return rd32(w + 0x84u);
}
