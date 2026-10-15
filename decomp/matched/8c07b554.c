#include "tc_rt.h"

void fn_8c07b554(s32 param_1, u32 param_2, u32 param_3)
{
    u32 base = (u32)param_1;
    u32 sp = 0x8cffe000u - 24u;
    u32 r3;
    u32 r11;
    u32 r12;
    u32 r4v;
    u32 res;
    TcArgs a = {0};

    /* locals below the frame: param_2 at @(4,r15), param_3 at @r15 */
    wr32(sp + 4u, param_2);
    wr32(sp, param_3);

    /* 0x6c counter += 1 */
    r3 = rd32(base + 0x6cu) + 1u;
    wr32(base + 0x6cu, r3);
    r12 = rd32(base + 0x70u);
    r11 = rd32(base + 0x6cu);
    r11 = r11 << 3;

    /* call 0x8c04f0cc(r11) */
    a.r[0] = r11;
    a.r[1] = param_2;
    a.r[2] = param_3;
    a.r[3] = 0u;
    res = tc_call(0x8c04f0ccu, &a);
    wr32(base + 0x70u, res);

    r3 = rd32(base + 0x70u);
    if (r3 != 0u) {
        if (r12 != 0u) {
            /* call 0x8c0681c4(@(0x70), r12, r11 - 8) */
            a = (TcArgs){0};
            a.r[0] = rd32(base + 0x70u);
            a.r[1] = r12;
            a.r[2] = r11 - 8u;
            a.r[3] = 0u;
            (void)tc_call(0x8c0681c4u, &a);

            /* call 0x8c04f102(r12) */
            a = (TcArgs){0};
            a.r[0] = r12;
            a.r[1] = r12;
            a.r[2] = r11 - 8u;
            a.r[3] = 0u;
            (void)tc_call(0x8c04f102u, &a);
        }
        r4v = rd32(base + 0x6cu);
        r4v = r4v << 3;
        r3 = rd32(base + 0x70u);
        r4v = r4v + r3;
        r4v = r4v - 8u;
        wr32(r4v, param_2);
        wr32(r4v + 4u, param_3);
    } else {
        wr32(base + 0x70u, r12);
    }
}
