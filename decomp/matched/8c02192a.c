#include "tc_rt.h"

void fn_8c02192a(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r1;
    u32 r3;
    u32 p;
    u32 q;
    f32 fr2;
    f32 fr3;

    if (rd32(0x8c0a5ac4u) == 0 || r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    p = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r4);
    if ((s32)rd32(rd32(p + 256u)) < 9) {
        return;
    }

    q = rd32(p + 268u);
    r5 = rd32(q + 316u);
    r5 = 620u * r5;
    r1 = rd32(q + 256u);
    r3 = rd32(q + 252u);
    fr3 = (f32)(s32)r1;
    fr2 = (f32)(s32)r3;
    r5 = r5 + 0x8c0d5904u;
    fr3 = fr3 / fr2;
    wrf32(r5 + 600u, fr3);

    r3 = rd32(q + 548u);
    r1 = rd32(q + 544u);
    fr3 = (f32)(s32)r3;
    fr2 = (f32)(s32)r1;
    fr3 = fr3 / fr2;
    wrf32(r5 + 604u, fr3);

    r3 = rd32(q + 628u);
    wr32(r5 + 608u, r3);
    r1 = rd32(q + 656u);
    wr32(r5 + 612u, r1);
    r3 = rd32(q + 684u);
    wr32(r5 + 616u, r3);
}
