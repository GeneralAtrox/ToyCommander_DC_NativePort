#include "tc_rt.h"

void fn_8c03d2e6(s32 param_1, u32 param_r5)
{
    u32 p;
    u32 x;
    u32 r4;
    u32 r11;
    u32 r12;
    u32 r13;
    s32 n;
    TcArgs a;

    p = (u32)param_1;
    x = rd32(p + 268u);
    r4 = rd32(x + 316u);

    if (rd32(0x8c0a5ac4u) == 0u) {
        a.r[0] = r4;
        a.r[1] = param_r5;
        a.r[2] = 0u;
        a.r[3] = 0u;
        r12 = tc_call(0x8c03ffa8u, &a);
    } else {
        r12 = 0x8c0d5904u + 620u * r4;
    }

    r13 = r12 + 160u;
    n = (s32)rd32(r12 + 156u);
    r11 = 0u;
    if (n > 0) {
        for (;;) {
            u32 q = rd32(rd32(r13) + 268u);
            s32 lhs = (s32)rd32(x + 328u);
            s32 rhs = (s32)rd32(q + 328u);

            if (lhs < rhs) {
                a.r[0] = r13 + 4u;
                a.r[1] = r13;
                a.r[2] = (rd32(r12 + 156u) - r11) << 2;
                a.r[3] = 0u;
                (void)tc_call(0x8c0681c4u, &a);
                break;
            }

            r11 += 1u;
            n = (s32)rd32(r12 + 156u);
            r13 += 4u;
            if ((s32)r11 >= n) {
                break;
            }
        }
    }

    wr32(r13, p);
    wr32(r12 + 156u, rd32(r12 + 156u) + 1u);
}
