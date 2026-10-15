#include "tc_rt.h"

void fn_8c049548(s32 param_1, u32 param_2, s32 param_3)
{
    TcArgs a;
    u32 g;
    u32 p;
    u32 pa;
    u32 b;
    u32 r;

    g = rd32(0x8c0c78a0u);
    p = rd32(g + 0x1c8u);
    pa = rd32(p + (((u32)param_1 - 1u) << 2));
    b = pa + 0x254u;

    if ((rd32(b + 4u) & 0x20u) != 0u) {
        wr32(b + 4u, rd32(b + 4u) & 0xffffffdfu);
    }
    wr32(b, param_2);

    a.r[0] = param_2;
    a.r[1] = param_2;
    a.r[2] = (u32)param_3;
    a.r[3] = 0u;
    r = tc_call(0x8c0488f0u, &a);

    wr32(b + 8u, r + (u32)param_3);
    wr32(b + 0xcu, 0u);
    wr32(b + 0x10u, 0xffffffffu);

    a.r[0] = pa;
    a.r[1] = param_2;
    a.r[2] = (u32)param_3;
    a.r[3] = 0u;
    tc_call(0x8c03583cu, &a);
}
