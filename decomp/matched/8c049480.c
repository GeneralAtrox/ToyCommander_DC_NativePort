#include "tc_rt.h"

void fn_8c049480(s32 param_2)
{
    TcArgs a = {0};
    u32 r13 = ((u32)param_2 - 1u) << 2;
    u32 base = rd32(0x8c0c78a0u);
    u32 tbl = rd32(base + 456u);
    u32 p = rd32(tbl + r13);
    u32 q;
    u32 flags;
    u32 v;
    u32 rr;

    a.r[0] = 284u + p;
    a.r[1] = 596u + p;
    a.r[2] = 312u;
    (void)tc_call(0x8c04efa8u, &a);

    a.r[0] = 596u + p;
    a.r[1] = 312u;
    (void)tc_call(0x8c04eed8u, &a);

    flags = rd32(p + 100u);
    if ((flags & 0x20u) != 0u) {
        q = rd32(p + 264u);
        v = rd32(q + 276u);
        v = v & 0xFFFFFFFBu;
        wr32(q + 276u, v);
    }

    flags = rd32(p + 100u);
    if ((flags & 0x80u) != 0u) {
        rr = rd32(p + 268u);
        wrf32(rr + 348u, 0.0f);
        wrf32(rr + 352u, 0.0f);
    }
}
