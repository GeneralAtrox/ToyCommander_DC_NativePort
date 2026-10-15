#include "tc_rt.h"

u32 fn_8c0470e8(s32 param_1, u32 param_2)
{
    /* r15 after the prologue: frame of 20 bytes below the saved registers. */
    u32 sp = 0x8cffdfdcu;
    u32 g;
    u32 node;
    u32 p;
    u32 x;
    u32 r4;
    TcArgs a;
    TcArgs b;

    g = rd32(0x8c0c78a0u);
    g = rd32(g + 204u);

    wr32(sp, (u32)param_1);
    wr32(sp + 4u, g + 172u);

    a.r[0] = sp + 8u;
    a.r[1] = param_2;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = 0.0f;
    tc_call(0x8c04365eu, &a);

    b.r[0] = sp + 8u;
    b.r[1] = 0u;
    b.r[2] = 0u;
    b.r[3] = 0u;
    b.fr[0] = 0.0f;
    if (tc_call(0x8c04489eu, &b) == 0u) {
        return 0u;
    }

    r4 = rd32(g + 60u);
    x = rd32(sp + 16u) * rd32(g + 64u);
    x = r4 * x + r4 * rd32(sp + 12u) + rd32(sp + 8u);
    node = x * 12u + rd32(sp + 4u);

    for (;;) {
        node = rd32(node);
        if (node == 0u) {
            return 0u;
        }
        if (rd32(node + 8u) != 1u) {
            continue;
        }
        p = rd32(node + 4u);
        if (rd32(sp) == p) {
            continue;
        }
        if ((rd32(p + 100u) & 2u) != 0u) {
            continue;
        }
        if ((rd32(p + 100u) & 4u) == 0u) {
            continue;
        }
        a.r[0] = rd32(p + 264u);
        a.r[1] = param_2;
        a.r[2] = 0u;
        a.r[3] = 0u;
        a.fr[0] = 0.0f;
        if (tc_call(0x8c047062u, &a) == 0u) {
            continue;
        }
        return 1u;
    }
}
