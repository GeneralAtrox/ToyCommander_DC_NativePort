#include "tc_rt.h"

u32 fn_8c050634(u32 param_1, s32 param_2)
{
    TcArgs a = {0};
    u32 p = param_1;
    u32 v;
    u32 q;
    s32 f;
    s32 r;
    u32 x;
    u32 flag;
    u32 base;
    u32 sp = 0x8cffe000u - 0x30u; /* r15 after the prologue */

    v = rd32(p);
    if (v != 0xcau && v != 0xc8u) {
        return 1;
    }

    q = rd32(p + 4);
    f = (v != 0xcau) ? 1 : 0;

    a.r[0] = (u32)param_2;
    a.r[1] = (u32)f;
    a.r[2] = q;
    a.r[3] = (u32)param_2;
    r = (s32)tc_call(0x8c0505deu, &a);
    x = (u32)r;

    if (r == -1) {
        flag = (rd32(p) != 0xcau) ? 1u : 0u;
        wr32(sp + 0, flag);
        wr32(sp + 4, rd32(p + 4));

        a.r[0] = sp + 8;
        a.r[1] = 0x14u;
        a.r[2] = q;
        a.r[3] = (u32)param_2;
        tc_call(0x8c04eed8u, &a);

        wr32(sp + 8, rd32(sp + 4));
        wr32(sp + 12, rd32(sp + 0));

        a.r[0] = (u32)param_2;
        a.r[1] = sp + 8;
        a.r[2] = q;
        a.r[3] = (u32)param_2;
        x = tc_call(0x8c050548u, &a);
    }

    base = rd32((u32)param_2 + 8u);
    a.r[0] = x * 20u + base;
    a.r[1] = p + 4;
    a.r[2] = q;
    a.r[3] = (u32)param_2;
    tc_call(0x8c050490u, &a);

    return 1;
}
