#include "tc_rt.h"

u32 fn_8c0414e2(u32 param_1, u32 param_2)
{
    TcArgs a = {{0, 0, 0, 0}, {0}};
    u32 entry_r8 = sh4_r(8);
    u32 r8 = param_2;
    u32 r10 = 0x8c09fbd0u;
    u32 r11 = param_1;
    u32 r12 = 0;
    u32 r13;
    u32 v;

    sh4_set_r(8, r8);
    a.r[0] = 0x8c0d64c8u;
    a.r[1] = param_1;
    a.r[2] = 0x8c0d6478u;
    r13 = tc_call(0x8c041202u, &a);
    if ((s32)r13 <= 0) {
        a.r[0] = r10;
        a.r[1] = 0x278u;
        a.s[0] = 0x8c09fc50u;
        a.s[1] = r11;
        tc_call(0x8c0163e6u, &a);
    } else {
        a.r[0] = r13;
        r12 = tc_call(0x8c0411a2u, &a);
        if (r12 == 0) {
            a.r[0] = r10;
            a.r[1] = 0x273u;
            a.s[0] = 0x8c09fc7cu;
            a.s[1] = r11;
            a.s[2] = rd32(0x8c0d6450u) - rd32(0x8c0d6474u);
            a.s[3] = rd32(0x8c0d644cu) - rd32(0x8c0d6474u) + r13;
            tc_call(0x8c0163e6u, &a);
        } else {
            a.r[0] = 0x8c0d64c8u;
            a.r[1] = 0x8c0d6478u;
            a.r[2] = r12;
            if (tc_call(0x8c0412b4u, &a) == 0) {
                a.r[0] = r10;
                a.r[1] = 0x26eu;
                a.s[0] = 0x8c09fc2cu;
                a.s[1] = r11;
                tc_call(0x8c0163e6u, &a);
            } else if (r8 != 0) {
                r11 = rd32(r12);
                r10 = r12;
                r12 = r12 + 4;
                if ((s32)r11 > 0) {
                    r13 = r12;
                    do {
                        v = rd32(r13) + r10;
                        wr32(r13, v);
                        a.r[0] = v;
                        r13 = r13 + 4;
                        tc_call(r8, &a);
                        r11 = r11 - 1;
                    } while ((s32)r11 > 0);
                }
            }
        }
    }
    sh4_set_r(8, entry_r8);
    return r12;
}
