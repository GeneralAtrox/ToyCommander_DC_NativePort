#include "tc_rt.h"

void fn_8c072fa8(u32 param_1, s32 param_2)
{
    u32 p;
    u32 cnt;
    u32 base;
    u32 r3;
    u32 r4;
    u32 r12;
    u32 r13;
    TcArgs a;

    /* r14 is runtime state the callee reads; the original leaves it unchanged. */
    sh4_set_r(14, sh4_r(14));

    p = param_1;
    cnt = (u32)param_2 - 2u;
    base = rd32(0x8c0fc390u);

    r4 = ((u32)rd16(p)) << 4;
    p = p + 4u;
    r13 = ((u32)rd16(p)) << 4;
    p = p + 4u;
    r12 = ((u32)rd16(p)) << 4;

    r4 = r4 + base;
    r13 = r13 + base;
    r12 = r12 + base;

    for (;;) {
        a.r[0] = r4;
        a.r[1] = r13;
        a.r[2] = r12;
        a.r[3] = 0u;
        (void)tc_call(0x8c058562u, &a);

        cnt = cnt - 1u;
        if (cnt == 0u) {
            break;
        }

        r4 = r13;
        r13 = r12;
        p = p + 4u;
        r3 = rd32(0x8c0fc390u);
        r12 = (((u32)rd16(p)) << 4) + r3;
    }
}
