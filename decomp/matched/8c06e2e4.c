#include "tc_rt.h"

u32 fn_8c06e2e4(s32 param_1, u32 param_2, u32 param_3)
{
    u32 sp = 0x8cffe000u;
    u32 r13 = (u32)param_1;
    u32 r12;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 t;
    TcArgs args = {
        {0u, 0u, 0u, 0u},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
        {0u, 0u, 0u, 0u}
    };

    /* mov.l r13,@-r15 (r13 known); mov.l r5,@r15 (delay slot of bt/s) */
    wr32(sp - 4u, r13);
    wr32(sp - 16u, param_2);

    if (r13 == 0u) {
        return 0u;
    }

    a = rd32(r13 + 0x104u);
    b = rd32(r13 + 0x108u);
    c = rd32(r13 + 0x100u);
    d = c - (b - a);
    if (d == 0u) {
        return 0u;
    }

    /* cmp/hs r6,r4: r12 = (d >=u param_3) ? param_3 : d */
    if (d >= param_3) {
        r12 = param_3;
    } else {
        r12 = d;
    }

    args.r[0] = rd32(sp - 16u);
    args.r[1] = rd32(r13 + 0x108u);
    args.r[2] = r12;
    (void)tc_call(0x8c04efa8u, &args);

    t = rd32(r13 + 0x108u) + r12;
    wr32(r13 + 0x108u, t);

    c = rd32(r13 + 0x100u);
    a = rd32(r13 + 0x104u);
    b = rd32(r13 + 0x108u);
    if (b > (a + c)) {
        c = rd32(r13 + 0x100u);
        a = rd32(r13 + 0x104u);
        wr32(r13 + 0x108u, a + c);
    }

    return r12;
}
