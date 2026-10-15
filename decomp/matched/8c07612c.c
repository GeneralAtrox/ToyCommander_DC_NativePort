#include "tc_rt.h"

void fn_8c07612c(s32 param_1, s32 param_2)
{
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};
    TcArgs a4 = {0};
    TcArgs a5 = {0};
    TcArgs a6 = {0};
    u32 p1 = (u32)param_1;
    /* r15 = 0x8cffe000 - 28 (7 pushes) + 0xffffff00 (add r0,r15) */
    u32 sp = 0x8cffe000u - 28u + 0xffffff00u;
    u32 r13 = (u32)param_2;
    u32 rv;
    u32 r9;
    u32 r11;
    u32 r3;
    u32 r5;
    s32 exit_r5 = -1;

    if (r13 != 0u) {
        a1.r[0] = r13;
        a1.r[1] = 0x8c0a276cu;
        rv = tc_call(0x8c067ed8u, &a1);
        if (rv != 0u) {
            a2.r[0] = r13;
            rv = tc_call(0x8c04ca3cu, &a2);
            a3.rlo[0] = sp;
            a3.rlo[1] = rv;
            (void)tc_call(0x8c067e88u, &a3);
            a4.r[0] = sp;
            r9 = tc_call(0x8c068320u, &a4);
            r5 = rd32(p1 + 0x240u + 4u);
            r3 = rd32(p1 + 0x240u);
            r5 = 0u * r5 + r3;
            r11 = r5;
            r3 = rd32(p1 + 0x20cu);
            if ((s32)r3 > 0) {
                r13 = 0u;
                for (;;) {
                    a5.r[0] = rd32(r11);
                    a5.r[1] = sp;
                    a5.r[2] = r9;
                    rv = tc_call(0x8c04f804u, &a5);
                    if (rv == 0u) {
                        exit_r5 = (s32)r13;
                        break;
                    }
                    r13 = r13 + 1u;
                    r3 = rd32(p1 + 0x20cu);
                    r11 = r11 + 4u;
                    if ((s32)r13 >= (s32)r3) {
                        break;
                    }
                }
            }
        }
    }

    a6.r[0] = rd32(p1 + 0x230u);
    a6.r[1] = (u32)exit_r5;
    (void)tc_call(0x8c076d44u, &a6);
}
