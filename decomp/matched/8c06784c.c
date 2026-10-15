#include "tc_rt.h"

s32 fn_8c06784c(s32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f } };
    u32 base;
    u32 r11;
    u32 r0;
    u32 r13;

    a.r[0] = (u32)param_1;
    a.r[1] = param_2;
    a.r[2] = param_3;
    a.r[3] = param_4;
    r13 = tc_call(0x8c0679aa, &a);
    if (r13 != 0u) {
        base = 0x8c0ff0e4u + (u32)param_1 * 0x5cu;
        wr32(base + 0x54u, (u32)param_5);
        wr32(base + 0x50u, param_4);
        r11 = rd32(base);
        a.r[0] = r11;
        a.r[1] = param_2;
        a.r[2] = param_3;
        a.r[3] = 0u;
        r0 = tc_call(0x8c0b113c, &a);
        if (r0 == 0u) {
            if (param_5 == 0) {
                do {
                    a.r[0] = r11;
                    r0 = tc_call(0x8c0b1018, &a);
                } while (r0 != 0u);
                if (rd32(base + 0x14u) != 0u) {
                    r13 = 0u;
                }
            }
        } else {
            r13 = 0u;
        }
    }
    return (s32)r13;
}
