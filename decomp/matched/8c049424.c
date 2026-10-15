#include "tc_rt.h"

void fn_8c049424(s32 param_1, s32 param_2, s32 param_3)
{
    u32 g = 0x8c0c78a0u;
    u32 a;
    u32 b;
    u32 base;
    u32 d;
    u32 e;
    u32 f;
    u32 h;

    a = rd32(rd32(g) + 456u);
    b = rd32(a + ((u32)param_1 - 1u) * 4u);
    base = b + 596u;
    wr32(base + 4u, (u32)param_3 + 1u);
    wr32(base, (u32)param_2);
    d = rd32(rd32(g) + 336u);
    e = rd32(d + ((u32)param_2 - 1u) * 4u);
    wr32(base + 8u, e);
    wr32(base + 12u, 0u);
    wr32(base + 16u, 0xffffffffu);
    f = rd32(base + 32u);
    if (f == 0u) {
        h = rd32(b + 264u);
        wr32(base + 32u, h);
    }
}
